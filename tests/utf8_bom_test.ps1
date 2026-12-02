# Kiem thu tu dong xu li UTF-8 BOM khi doc 3 file DuLieu/*.txt
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_bom_test_" + [Guid]::NewGuid().ToString("N"))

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
    if ($LASTEXITCODE -ne 0) {
        throw "Bien dich that bai (exit $LASTEXITCODE):`n$BuildOut"
    }
    if ($BuildOut) {
        throw "Phat hien canh bao bien dich:`n$BuildOut"
    }

    $DataDir = Join-Path $TempDir "DuLieu"
    New-Item -ItemType Directory -Path $DataDir -Force | Out-Null
    $Bom = [byte[]](0xEF, 0xBB, 0xBF)

    foreach ($Name in @("HangHoa.txt", "DonHang.txt", "Admin.txt")) {
        $Raw = [System.IO.File]::ReadAllBytes((Join-Path $Root "DuLieu\$Name"))
        if ($Raw.Length -lt 3 -or $Raw[0] -ne 0xEF -or $Raw[1] -ne 0xBB -or $Raw[2] -ne 0xBF) {
            $WithBom = New-Object byte[] ($Bom.Length + $Raw.Length)
            [Array]::Copy($Bom, 0, $WithBom, 0, $Bom.Length)
            [Array]::Copy($Raw, 0, $WithBom, $Bom.Length, $Raw.Length)
            $Raw = $WithBom
        }
        [System.IO.File]::WriteAllBytes((Join-Path $DataDir $Name), $Raw)
    }

    $StdinLines = @(
        "",          # tamDung bat dau
        "1",         # Hien thi hang hoa
        "0",         # Thoat sap xep
        "c",         # Tiep tuc menu chinh
        "4",         # Quan li
        "admin",     # User dong 1 (co BOM)
        "admin123",  # Password
        "",          # tamDung sau dang nhap
        "0",         # Dang xuat ve menu chinh
        "3",         # Dat hang
        "Le Minh Cuong",
        "99 Vo Van Tan",
        "0987654321",
        "A001",
        "1",
        "k",
        "c",
        "k",         # Ket thuc
        ""
    )
    $StdinText = ($StdinLines -join "`n")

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

    $Stdout = $Proc.StandardOutput.ReadToEnd()
    $Stderr = $Proc.StandardError.ReadToEnd()
    if (-not $Proc.WaitForExit(15000)) {
        $Proc.Kill()
        throw "Chuong trinh bi treo!"
    }
    if ($Proc.ExitCode -ne 0) {
        throw "Exit code != 0 ($($Proc.ExitCode)):`n$Stderr"
    }

    if ($Stdout -match "dong sai dinh dang") {
        throw "Van con loi parse file BOM:`n$Stdout"
    }
    if ($Stdout -notmatch "A001" -or $Stdout -notmatch "Tong so mat hang: 8") {
        throw "Khong doc du 8 mat hang (mat A001 do BOM):`n$Stdout"
    }
    if ($Stdout -notmatch "Dang nhap thanh cong! Xin chao quan tri vien admin\.") {
        throw "Khong dang nhap duoc admin dong 1 co BOM:`n$Stdout"
    }
    if ($Stdout -notmatch "Don hang dang cho xu li \(Don so 3\)") {
        throw "Khong doc dung #NEXT|3 co BOM:`n$Stdout"
    }

    $DhAfter = [System.IO.File]::ReadAllText((Join-Path $DataDir "DonHang.txt"), [System.Text.Encoding]::UTF8)
    if (-not $DhAfter.StartsWith("#NEXT|4")) {
        throw "DonHang.txt khong tang #NEXT|4 sau khi dat don:`n$DhAfter"
    }

    Write-Host "PASS: utf8_bom_test.ps1 (0 warning, doc dung 3 file UTF-8 co BOM)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
