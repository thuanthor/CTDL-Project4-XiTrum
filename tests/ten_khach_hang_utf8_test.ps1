# Kiem thu tu dong ho tro ten khach hang tieng Viet co dau UTF-8
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_utf8_name_test_" + [Guid]::NewGuid().ToString("N"))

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
        "A002|Quan jean nu|Viet Nam|Xanh|350000|15/10/2026|30"
    ) -join "`n"
    $FixtureDH = @(
        "#NEXT|3",
        "1|Nguyen Van An|12 Le Loi, Quan 1, TP.HCM|0901234567|11/11/2026|450000|A001:3:450000",
        "2|Tran Thi Binh|45 Nguyen Hue, Quan 1, TP.HCM|0912345678|12/11/2026|350000|A002:1:350000"
    ) -join "`n"
    $FixtureAD = @("admin|admin123", "user1|12345678") -join "`n"
    [System.IO.File]::WriteAllText((Join-Path $DataDir "HangHoa.txt"), $FixtureHH + "`n", $Utf8NoBom)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "DonHang.txt"), $FixtureDH + "`n", $Utf8NoBom)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "Admin.txt"), $FixtureAD + "`n", $Utf8NoBom)

    function Invoke-App([string]$InputText) {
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
        $Writer.Write($InputText)
        $Writer.Flush()
        $Writer.Close()

        $Out = $Proc.StandardOutput.ReadToEnd()
        $Err = $Proc.StandardError.ReadToEnd()
        if (-not $Proc.WaitForExit(15000)) {
            $Proc.Kill()
            throw "Chuong trinh bi treo!"
        }
        if ($Proc.ExitCode -ne 0) { throw "Exit code $($Proc.ExitCode): $Err" }
        return $Out
    }

    # Test 1: Chap nhan ten tieng Viet co dau ("Nguyễn Văn An", "Đỗ Vũ")
    $ValidName1 = "Nguy$([char]0x1EC5)n V$([char]0x0103)n An"
    $ValidName2 = "$([char]0x0110)$([char]0x1ED7) V$([char]0x0169)"
    $SingleUtf8 = "$([char]0x00C1)" # "Á" (1 ky tu UTF-8, 2 bytes -> phai bi tu choi < 2 ky tu)

    $Out1 = Invoke-App ((@(
        "",
        "3", $ValidName1, "12 Le Loi", "0987654321", "A001", "1", "k", "c", "c",
        "3", $ValidName2, "45 Nguyen Hue", "0987654322", "A002", "1", "k", "c", "k",
        ""
    ) -join "`n"))
    if ($Out1 -notmatch "Don hang dang cho xu li \(Don so 3\)") { throw "Tu choi ten tieng Viet co dau 1:`n$Out1" }
    if ($Out1 -notmatch "Don hang dang cho xu li \(Don so 4\)") { throw "Tu choi ten tieng Viet co dau 2:`n$Out1" }

    # Test 2: Khoi dong lai doc DonHang.txt chua ten UTF-8 khong bao loi dong
    $OutReload = Invoke-App ((@("", "0", "") -join "`n"))
    if ($OutReload -match "dong sai dinh dang") { throw "Doc lai DonHang.txt chua ten UTF-8 bi loi:`n$OutReload" }

    # Test 3: Tu choi 1 ky tu UTF-8 ("Á"), 1 ky tu ASCII ("A"), co so ("Nguyễn 123"), co ky tu dac biet ("Nguyễn @ An")
    $InvalidNames = @(
        $SingleUtf8,
        "A",
        "Nguy$([char]0x1EC5)n 123",
        "Nguy$([char]0x1EC5)n @ An",
        "Nguy$([char]0x1EC5)n | An"
    )
    foreach ($Bad in $InvalidNames) {
        $OutBad = Invoke-App ((@("", "3", $Bad, "k", "") -join "`n"))
        if ($OutBad -notmatch "Ten khach hang khong hop le") {
            throw "Khong chan ten khong hop le '$Bad':`n$OutBad"
        }
    }

    Write-Host "PASS: ten_khach_hang_utf8_test.ps1 (chap nhan UTF-8 tieng Viet, chan 1 ky tu/so/ky tu la)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
