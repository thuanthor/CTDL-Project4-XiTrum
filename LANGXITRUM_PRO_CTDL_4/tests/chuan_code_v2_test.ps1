# Kiem tra tu dong tuan thu C++ Coding Standard V2 tren toan bo 30 tep .h/.cpp
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_std_test_" + [Guid]::NewGuid().ToString("N"))

try {
    $Dirs = @("src\CauTrucDuLieu", "src\DoiTuong", "src\TienIch", "src\GiaoDien", "src\NghiepVu")
    $AllFiles = @(Get-Item (Join-Path $Root "main.cpp")) +
        (Get-ChildItem -Path ($Dirs | ForEach-Object { Join-Path $Root $_ }) -Include *.h,*.cpp -Recurse)
    $Headers = $AllFiles | Where-Object { $_.Extension -eq ".h" }

    if ($AllFiles.Count -ne 30) {
        throw "Ky vong 30 tep nguon C++, tim thay $($AllFiles.Count)"
    }

    $TabLines = 0
    $FourSpaceLines = 0
    $GotoCount = 0
    $BoolEqCount = 0
    $SameLineBraceCount = 0
    $UsingInHeaderCount = 0
    $MissingGuardFiles = @()
    $MissingDoxygenMethods = @()

    foreach ($F in $AllFiles) {
        $Lines = [System.IO.File]::ReadAllLines($F.FullName, [System.Text.Encoding]::UTF8)
        $IsHeader = ($F.Extension -eq ".h")

        if ($IsHeader) {
            $HasIfndef = ($Lines | Where-Object { $_ -match '^#ifndef\s+\w+_H_INCLUDED_' }).Count -ge 1
            $HasDefine = ($Lines | Where-Object { $_ -match '^#define\s+\w+_H_INCLUDED_' }).Count -ge 1
            $HasEndif  = ($Lines | Where-Object { $_ -match '^#endif' }).Count -ge 1
            if (-not ($HasIfndef -and $HasDefine -and $HasEndif)) {
                $MissingGuardFiles += $F.Name
            }
        }

        for ($idx = 0; $idx -lt $Lines.Count; $idx++) {
            $Line = $Lines[$idx]
            if ($Line -match '^\t') { $TabLines++ }
            if ($Line -match '^ {4}') { $FourSpaceLines++ }
            if ($Line -match '\bgoto\b' -and $Line -notmatch '^\s*//') { $GotoCount++ }
            if ($Line -match '(==\s*true|==\s*false|!=\s*true|!=\s*false)' -and $Line -notmatch '^\s*//') { $BoolEqCount++ }
            if ($IsHeader -and $Line -match '\busing\s+namespace\b') { $UsingInHeaderCount++ }
            # Kiem tra ngoac Allman (bo qua khoi tao mang/struct dang "= {" va comment)
            if ($Line -notmatch '^\s*(//|\*)' -and $Line -notmatch '=\s*\{' -and $Line -match '^\t*(if|else|for|while|switch|class|enum|do)\b.*\{\s*$') {
                $SameLineBraceCount++
            }
        }

        # Kiem tra block Doxygen truoc moi khai bao ham trong file .h (bo qua HangSo.h)
        if ($IsHeader -and $F.Name -ne "HangSo.h") {
            for ($idx = 0; $idx -lt $Lines.Count; $idx++) {
                $Line = $Lines[$idx]
                if ($Line -match '^\t(static\s+|explicit\s+|virtual\s+)?([A-Za-z_][\w:<>,\s\*&]*\s+)?~?[A-Za-z_]\w*\s*\(' -and
                    $Line -notmatch '^\t(if|while|for|switch|return|else)\b' -and
                    $Line -notmatch '^\tfriend\b') {
                    # Bo qua dong tiep noi cua mot khai bao nhieu dong
                    if ($idx -gt 0 -and $Lines[$idx - 1] -match ',\s*$') { continue }
                    # Tim ve phia tren bo qua template <...>
                    $Prev = $idx - 1
                    while ($Prev -ge 0 -and ($Lines[$Prev] -match '^\t*template\s*<' -or $Lines[$Prev] -match '^\s*$')) {
                        $Prev--
                    }
                    if ($Prev -lt 0 -or $Lines[$Prev] -notmatch '\*{5,}/') {
                        $MissingDoxygenMethods += "$($F.Name):$($idx + 1): $($Line.Trim())"
                    }
                }
            }
        }
    }

    if ($FourSpaceLines -ne 0) { throw "Con $FourSpaceLines dong thut bang 4 spaces!" }
    if ($TabLines -lt 2000) { throw "So dong thut bang tab qua thap ($TabLines)!" }
    if ($GotoCount -ne 0) { throw "Phat hien $GotoCount lenh goto!" }
    if ($BoolEqCount -ne 0) { throw "Phat hien $BoolEqCount so sanh == true / == false!" }
    if ($SameLineBraceCount -ne 0) { throw "Phat hien $SameLineBraceCount dau '{' cung dong!" }
    if ($UsingInHeaderCount -ne 0) { throw "Phat hien $UsingInHeaderCount 'using namespace' trong .h!" }
    if ($MissingGuardFiles.Count -ne 0) { throw "Thieu include guard o: $($MissingGuardFiles -join ', ')" }
    if ($MissingDoxygenMethods.Count -ne 0) {
        throw "Thieu block Doxygen o $($MissingDoxygenMethods.Count) ham:`n$($MissingDoxygenMethods -join "`n")"
    }

    # Bien dich voi -Wall -Wextra (0 warning)
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "std_check.exe"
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

    Write-Host "PASS: chuan_code_v2_test.ps1 (30 tep, Tab=$TabLines, 4Space=0, Guards=$($Headers.Count)/$($Headers.Count), Doxygen=100%, 0 warning)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
