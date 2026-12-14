# Kiem thu tu dong kiem tra cot TongTien trong DonHang::taoTuChuoi
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_tongtien_test_" + [Guid]::NewGuid().ToString("N"))

try {
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "main_test.exe"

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
    if ($BuildOut) { throw "Phat hien canh bao:`n$BuildOut" }

    $DataDir = Join-Path $TempDir "DuLieu"
    New-Item -ItemType Directory -Path $DataDir -Force | Out-Null
    $Utf8NoBom = New-Object System.Text.UTF8Encoding($false)
    $FixtureHH = @(
        "A001|Ao thun nam|Viet Nam|Den|150000|10/10/2026|50",
        "B001|Giay the thao|Trung Quoc|Trang|650000|01/11/2026|20"
    ) -join "`n"
    $FixtureAD = @("admin|admin123", "user1|12345678") -join "`n"
    [System.IO.File]::WriteAllText((Join-Path $DataDir "HangHoa.txt"), $FixtureHH + "`n", $Utf8NoBom)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "Admin.txt"), $FixtureAD + "`n", $Utf8NoBom)

    # Ghi DonHang.txt gom 1 dong hop le + 3 dong loi (TongTien chu rac, TongTien am, TongTien lech tong muc)
    $DonHangContent = @(
        "#NEXT|5",
        "1|Nguyen Van An|12 Le Loi|0901234567|11/11/2026|450000|A001:3:450000",
        "2|Tran Thi Binh|45 Nguyen Hue|0912345678|12/11/2026|GARBAGE_999|B001:2:1300000",
        "3|Le Van Cuong|99 Vo Van Tan|0923456789|12/11/2026|-500|A001:1:150000",
        "4|Pham Thu Ha|10 Hai Ba Trung|0934567890|12/11/2026|999999|A001:1:150000"
    ) -join "`n"
    [System.IO.File]::WriteAllText((Join-Path $DataDir "DonHang.txt"), $DonHangContent + "`n", (New-Object System.Text.UTF8Encoding($false)))

    $StdinText = (@(
        "",          # tamDung bat dau
        "4",         # Quan li
        "admin",
        "admin123",
        "",          # tamDung sau dang nhap
        "1",         # Xu li don hang -> xem so don hop le trong hang doi
        "k",         # Khong xu li
        "k",         # Ket thuc
        ""
    ) -join "`n")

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
    $Writer = New-Object System.IO.StreamWriter($Proc.StandardInput.BaseStream, (New-Object System.Text.UTF8Encoding($false)))
    $Writer.Write($StdinText)
    $Writer.Flush()
    $Writer.Close()

    $Out = $Proc.StandardOutput.ReadToEnd()
    if (-not $Proc.WaitForExit(15000)) { $Proc.Kill(); throw "Chuong trinh bi treo!" }
    if ($Proc.ExitCode -ne 0) { throw "Exit code $($Proc.ExitCode)" }

    if ($Out -notmatch "File DuLieu/DonHang\.txt co 3 dong sai dinh dang, da bo qua\.") {
        throw "Khong phat hien du 3 dong TongTien loi:`n$Out"
    }
    if ($Out -notmatch "Co 1 don hang dang cho") {
        throw "So don hop le khong phai 1:`n$Out"
    }

    Write-Host "PASS: don_hang_tong_tien_test.ps1 (chan dung 3 dong TongTien rac/am/lech tong)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
