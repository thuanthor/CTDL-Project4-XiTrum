# Bo kiem thu toan dien PRO_CTDL_4 (TC-01..TC-10 + toan bo test chuyen biet)
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_full_test_" + [Guid]::NewGuid().ToString("N"))

try {
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "main_full_test.exe"
    $DataDir = Join-Path $TempDir "DuLieu"
    New-Item -ItemType Directory -Path $DataDir -Force | Out-Null

    # 1. Bien dich (0 warning)
    $Sources = @(
        (Join-Path $Root "main.cpp")
    ) + (Get-ChildItem (Join-Path $Root "src\DoiTuong\*.cpp") | ForEach-Object { $_.FullName }) `
      + (Get-ChildItem (Join-Path $Root "src\TienIch\*.cpp") | ForEach-Object { $_.FullName }) `
      + (Get-ChildItem (Join-Path $Root "src\GiaoDien\*.cpp") | ForEach-Object { $_.FullName }) `
      + (Get-ChildItem (Join-Path $Root "src\NghiepVu\*.cpp") | ForEach-Object { $_.FullName })

    $BuildArgs = @(
        "-std=c++11", "-Wall", "-Wextra", "-g",
        "-I$(Join-Path $Root 'src\CauTrucDuLieu')",
        "-I$(Join-Path $Root 'src\DoiTuong')",
        "-I$(Join-Path $Root 'src\TienIch')",
        "-I$(Join-Path $Root 'src\GiaoDien')",
        "-I$(Join-Path $Root 'src\NghiepVu')"
    ) + $Sources + @("-o", $ExePath)

    $BuildOut = & g++ @BuildArgs 2>&1
    if ($LASTEXITCODE -ne 0) { throw "Build that bai:`n$BuildOut" }
    if ($BuildOut) { throw "Canh bao bien dich:`n$BuildOut" }

    $Utf8NoBom = New-Object System.Text.UTF8Encoding($false)

    function Reset-Baseline {
        $HH = @(
            "A001|Ao thun nam|Viet Nam|Den|150000|10/10/2026|50",
            "A002|Quan jean nu|Viet Nam|Xanh|350000|15/10/2026|30",
            "B001|Giay the thao|Trung Quoc|Trang|650000|01/11/2026|20",
            "B002|Dep sandal|Thai Lan|Nau|220000|05/11/2026|0",
            "C001|Balo laptop|Viet Nam|Xam|480000|20/09/2026|15",
            "C002|Non luoi trai|Han Quoc|Do|120000|25/10/2026|40",
            "D001|Dong ho nam|Nhat Ban|Bac|1850000|12/08/2026|8",
            "D002|Tui xach nu|Y|Hong|950000|30/09/2026|12"
        ) -join "`n"
        $DH = @(
            "#NEXT|3",
            "1|Nguyen Van An|12 Le Loi, Quan 1, TP.HCM|0901234567|11/11/2026|450000|A001:3:450000",
            "2|Tran Thi Binh|45 Nguyen Hue, Quan 1, TP.HCM|0912345678|12/11/2026|1300000|B001:2:1300000"
        ) -join "`n"
        $AD = @("admin|admin123", "user1|12345678") -join "`n"

        [System.IO.File]::WriteAllText((Join-Path $DataDir "HangHoa.txt"), $HH + "`n", $Utf8NoBom)
        [System.IO.File]::WriteAllText((Join-Path $DataDir "DonHang.txt"), $DH + "`n", $Utf8NoBom)
        [System.IO.File]::WriteAllText((Join-Path $DataDir "Admin.txt"), $AD + "`n", $Utf8NoBom)
    }

    function Invoke-App([string[]]$Lines) {
        $Psi = New-Object System.Diagnostics.ProcessStartInfo
        $Psi.FileName = $ExePath
        $Psi.WorkingDirectory = $TempDir
        $Psi.UseShellExecute = $false
        $Psi.RedirectStandardInput = $true
        $Psi.RedirectStandardOutput = $true
        $Psi.RedirectStandardError = $true
        $Psi.StandardOutputEncoding = [System.Text.Encoding]::UTF8
        $Psi.StandardErrorEncoding = [System.Text.Encoding]::UTF8

        $Proc = [System.Diagnostics.Process]::Start($Psi)
        $Writer = New-Object System.IO.StreamWriter($Proc.StandardInput.BaseStream, $Utf8NoBom)
        $Writer.Write(($Lines -join "`n") + "`n")
        $Writer.Flush()
        $Writer.Close()

        $Out = $Proc.StandardOutput.ReadToEnd()
        $Err = $Proc.StandardError.ReadToEnd()
        if (-not $Proc.WaitForExit(15000)) { $Proc.Kill(); throw "Chuong trinh bi treo!" }
        if ($Proc.ExitCode -ne 0) { throw "Exit code $($Proc.ExitCode): $Err" }
        return $Out
    }

    # TC-01A & TC-01B: Hien thi & sap xep & kho rong
    Reset-Baseline
    $Out01A = Invoke-App @("", "1", "1", "2", "3", "4", "0", "k")
    if ($Out01A -notmatch "A001" -or $Out01A -notmatch "D002" -or $Out01A -notmatch "Het hang") { throw "Fail TC-01A" }
    [System.IO.File]::WriteAllText((Join-Path $DataDir "HangHoa.txt"), "", $Utf8NoBom)
    $Out01B = Invoke-App @("", "1", "k")
    if ($Out01B -notmatch "chua co hang hoa") { throw "Fail TC-01B" }

    # TC-02A..E: Tim kiem
    Reset-Baseline
    $Out02 = Invoke-App @("", "2", "nam", "c", "2", "  gIaY tHe ThAo  ", "c", "2", "sandal", "c", "2", "Laptop Gaming", "c", "2", "   ", "k")
    if ($Out02 -notmatch "Tim thay 2 mat hang" -or $Out02 -notmatch "B001" -or $Out02 -notmatch "B002" -or $Out02 -notmatch "Khong tim thay" -or $Out02 -notmatch "khong duoc de trong") {
        throw "Fail TC-02"
    }

    # TC-03A & TC-03B: Dat hang nhieu ma & kiem chung I/O
    Reset-Baseline
    $HhBefore = [System.IO.File]::ReadAllText((Join-Path $DataDir "HangHoa.txt"), $Utf8NoBom)
    $Out03 = Invoke-App @(
        "", "3", "Le Minh Cuong", "99 Vo Van Tan, Quan 3, TP.HCM", "0987654321", "c001", "2", "c", "C002", "5", "k", "c",
        "c", "3", "Pham Thu Ha", "10 Hai Ba Trung", "0933445566", "D001", "8", "k", "c", "k"
    )
    $HhAfter = [System.IO.File]::ReadAllText((Join-Path $DataDir "HangHoa.txt"), $Utf8NoBom)
    $DhAfter = [System.IO.File]::ReadAllText((Join-Path $DataDir "DonHang.txt"), $Utf8NoBom)
    if ($HhBefore -ne $HhAfter) { throw "Fail TC-03: HangHoa.txt bi thay doi khi dat hang!" }
    if ($DhAfter -notmatch "#NEXT\|5" -or $DhAfter -notmatch "1560000\|C001:2:960000,C002:5:600000" -or $DhAfter -notmatch "14800000\|D001:8:14800000") {
        throw "Fail TC-03: DonHang.txt khong khop:`n$DhAfter"
    }
    if ($Out03 -notmatch "Don hang dang cho xu li \(Don so 3\)" -or $Out03 -notmatch "Don hang dang cho xu li \(Don so 4\)") {
        throw "Fail TC-03: thieu thong bao don cho"
    }

    # TC-04: Rang buoc dat hang (het hang, vuot kha dung, SDT sai, ten 1 ky tu)
    Reset-Baseline
    $DhBefore04 = [System.IO.File]::ReadAllText((Join-Path $DataDir "DonHang.txt"), $Utf8NoBom)
    $Out04 = Invoke-App @(
        "", "3", "A", "c",
        "3", "Nguyen Van B", "123 Ly Thuong Kiet", "0909111222", "B002", "c",
        "3", "Nguyen Van B", "123 Ly Thuong Kiet", "0909111222", "A001", "48", "c",
        "3", "Nguyen Van B", "123 Ly Thuong Kiet", "8490123456", "k"
    )
    $DhAfter04 = [System.IO.File]::ReadAllText((Join-Path $DataDir "DonHang.txt"), $Utf8NoBom)
    if ($DhBefore04 -ne $DhAfter04) { throw "Fail TC-04: DonHang.txt bi thay doi khi nhap loi!" }
    if ($Out04 -notmatch "da het hang" -or $Out04 -notmatch "tu 1 den 47" -or $Out04 -notmatch "bat dau bang chu so 0") {
        throw "Fail TC-04:`n$Out04"
    }

    # TC-05B, TC-05C, TC-05D (pipe)
    Reset-Baseline
    $Out05B = Invoke-App @("", "4", "user1", "12345678", "", "0", "0")
    if ($Out05B -notmatch "Xin chao quan tri vien user1") { throw "Fail TC-05B" }
    $Out05C = Invoke-App @("", "4", "admin", "sai1", "", "admin", "sai2", "", "admin", "admin123", "", "0", "0")
    if ($Out05C -notmatch "lan 1/3" -or $Out05C -notmatch "lan 2/3" -or $Out05C -notmatch "Dang nhap thanh cong") { throw "Fail TC-05C" }
    $Out05D = Invoke-App @("", "4", "admin", "111", "", "admin", "222", "", "admin", "333")
    if ($Out05D -notmatch "Nhap sai 3 lan\. Thoat khoi he thong\.") { throw "Fail TC-05D" }

    # TC-06A & TC-06B: Xu li don FIFO & I/O
    Reset-Baseline
    $Out06 = Invoke-App @("", "4", "admin", "admin123", "", "1", "c", "c", "1", "c", "c", "1", "k")
    $Hh06 = [System.IO.File]::ReadAllText((Join-Path $DataDir "HangHoa.txt"), $Utf8NoBom)
    $Dh06 = [System.IO.File]::ReadAllText((Join-Path $DataDir "DonHang.txt"), $Utf8NoBom)
    if ($Hh06 -notmatch "A001\|Ao thun nam\|Viet Nam\|Den\|150000\|10/10/2026\|47" -or $Hh06 -notmatch "B001\|Giay the thao\|Trung Quoc\|Trang\|650000\|01/11/2026\|18") {
        throw "Fail TC-06: Ton kho tru khong dung:`n$Hh06"
    }
    if ($Dh06.Trim() -ne "#NEXT|3") { throw "Fail TC-06: DonHang.txt khong rong sau xu li 2 don:`n$Dh06" }
    if ($Out06 -notmatch "khong co don hang nao dang cho xu li") { throw "Fail TC-06B" }

    # TC-07: Them hang hoa moi + trung ma + gia/ngay sai
    Reset-Baseline
    $Out07 = Invoke-App @(
        "", "4", "admin", "admin123", "",
        "2", "1", "e001", "Ao khoac gio", "Viet Nam", "Xanh riu", "450000", "20/11/2026", "25", "c",
        "1", "a001", "c",
        "1", "E002", "Test", "VN", "Den", "150", "c",
        "1", "E002", "Test", "VN", "Den", "1500", "c",
        "1", "E002", "Test", "VN", "Den", "150000", "31/02/2026", "k"
    )
    $Hh07 = [System.IO.File]::ReadAllText((Join-Path $DataDir "HangHoa.txt"), $Utf8NoBom)
    if ($Hh07 -notmatch "E001\|Ao khoac gio\|Viet Nam\|Xanh riu\|450000\|20/11/2026\|25" -or $Hh07 -match "E002") {
        throw "Fail TC-07:`n$Hh07"
    }
    if ($Out07 -notmatch "da ton tai" -or $Out07 -notmatch "tu 1000 den" -or $Out07 -notmatch "boi so cua 1\.000" -or $Out07 -notmatch "Ngay nhap kho khong hop le") {
        throw "Fail TC-07 messages:`n$Out07"
    }

    # TC-08 & TC-09: Cap nhat so luong & Xoa hang hoa
    Reset-Baseline
    $Out0809 = Invoke-App @(
        "", "4", "admin", "admin123", "",
        "2", "3", "b002", "35", "c",
        "3", "C002", "0", "c",
        "3", "A001", "2", "c",
        "2", "A001", "c",
        "2", "C001", "k", "c",
        "2", "D002", "c", "k"
    )
    $Hh0809 = [System.IO.File]::ReadAllText((Join-Path $DataDir "HangHoa.txt"), $Utf8NoBom)
    if ($Hh0809 -notmatch "B002\|.*\|35" -or $Hh0809 -notmatch "C002\|.*\|0" -or $Hh0809 -notmatch "A001\|.*\|50" -or $Hh0809 -notmatch "C001\|" -or $Hh0809 -match "D002\|") {
        throw "Fail TC-08/09:`n$Hh0809"
    }

    # TC-10: Dieu huong sau thao tac/loi & lua chon menu sai
    Reset-Baseline
    $Out10 = Invoke-App @("", "9", "", "abc", "", "1", "0", "c", "2", "nam", "c", "0")
    if ($Out10 -notmatch "Lua chon khong hop le" -or $Out10 -notmatch "Ket thuc chuong trinh") {
        throw "Fail TC-10"
    }

    Write-Host "PASS: TC-01..TC-10 (chuc nang, rang buoc, I/O Truoc/Sau)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}

# 2. Chay toan bo cac test chuyen biet
foreach ($Script in @(
    "utf8_bom_test.ps1",
    "ten_khach_hang_utf8_test.ps1",
    "console_utf8_dat_hang_test.ps1",
    "don_hang_tong_tien_test.ps1",
    "dang_nhap_esc_test.ps1",
    "dang_nhap_ui_test.ps1",
    "chuan_code_v2_test.ps1"
)) {
    & powershell -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot $Script)
    if ($LASTEXITCODE -ne 0) {
        throw "Test $Script that bai (exit=$LASTEXITCODE)"
    }
}

Write-Host "ALL TESTS PASSED 100%!"
