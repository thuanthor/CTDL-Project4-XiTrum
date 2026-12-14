# Kiem thu WinAPI Console that: nhap ten khach hang & dia chi tieng Viet co dau (CP437 va CP65001)
# Xac minh: chap nhan ten co dau, hien thi dung dia chi co dau, vien phai khung khong bi lech va luu dung DonHang.txt
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_console_utf8_test_" + [Guid]::NewGuid().ToString("N"))

try {
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "main_test.exe"
    $HarnessExe = Join-Path $TempDir "console_utf8_harness.exe"
    $HarnessCpp = Join-Path $TempDir "console_utf8_harness.cpp"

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
    if ($LASTEXITCODE -ne 0) { throw "Build app that bai:`n$BuildOut" }
    if ($BuildOut) { throw "Canh bao bien dich:`n$BuildOut" }

    $HarnessCode = @'
#include <windows.h>
#include <cstdio>
#include <string>
#include <vector>

static void sendKey(HANDLE hIn, WORD vk, WCHAR ch)
{
    INPUT_RECORD recs[2];
    ZeroMemory(recs, sizeof(recs));
    recs[0].EventType = KEY_EVENT;
    recs[0].Event.KeyEvent.bKeyDown = TRUE;
    recs[0].Event.KeyEvent.wRepeatCount = 1;
    recs[0].Event.KeyEvent.wVirtualKeyCode = vk;
    recs[0].Event.KeyEvent.uChar.UnicodeChar = ch;
    recs[1] = recs[0];
    recs[1].Event.KeyEvent.bKeyDown = FALSE;
    DWORD written = 0;
    WriteConsoleInputW(hIn, recs, 2, &written);
    Sleep(15);
}

static void sendWideLine(HANDLE hIn, const wchar_t* s)
{
    for (size_t i = 0; s[i] != L'\0'; ++i)
    {
        sendKey(hIn, 0, s[i]);
    }
    sendKey(hIn, VK_RETURN, L'\r');
    Sleep(180);
}

static int runCase(const std::string& exePath, const std::string& workDir, UINT initialCp)
{
    FreeConsole();
    if (!AllocConsole())
    {
        return 1;
    }
    SetConsoleCP(initialCp);
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    std::string cmd = "\"" + exePath + "\"";
    std::vector<char> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back('\0');

    if (!CreateProcessA(NULL, &cmdBuf[0], NULL, NULL, TRUE, 0, NULL, workDir.c_str(), &si, &pi))
    {
        return 2;
    }

    Sleep(350);
    sendKey(hIn, VK_RETURN, L'\r'); // Nhan Enter de bat dau
    Sleep(300);
    sendWideLine(hIn, L"3"); // Dat hang
    Sleep(250);
    // "Thiện Phúc" va "25 nguyễn trãi"
    const wchar_t* wName = L"Thi\u1EC7n Ph\u00FAc";
    const wchar_t* wAddr = L"25 nguy\u1EC5n tr\u00E3i";
    sendWideLine(hIn, wName);
    sendWideLine(hIn, wAddr);
    sendWideLine(hIn, L"0987654321");
    sendWideLine(hIn, L"A001");
    sendWideLine(hIn, L"1");
    sendWideLine(hIn, L"k"); // khong dat them
    Sleep(350);

    // Chup bo dem console khi khung DON HANG SO 3 dang hien thi
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hOut, &csbi);
    SHORT width = csbi.dwSize.X;
    SHORT rows = csbi.dwSize.Y;
    std::vector<CHAR_INFO> buf(static_cast<size_t>(width) * static_cast<size_t>(rows));
    COORD bufSize = {width, rows};
    COORD bufCoord = {0, 0};
    SMALL_RECT readRect = {0, 0, static_cast<SHORT>(width - 1), static_cast<SHORT>(rows - 1)};
    ReadConsoleOutputW(hOut, &buf[0], bufSize, bufCoord, &readRect);

    bool foundName = false;
    bool foundAddr = false;
    int colRightName = -1;
    int colRightAddr = -1;
    int colRightPhone = -1;

    for (SHORT r = 0; r < rows; ++r)
    {
        std::wstring line;
        line.reserve(static_cast<size_t>(width));
        for (SHORT c = 0; c < width; ++c)
        {
            line.push_back(buf[static_cast<size_t>(r) * static_cast<size_t>(width) + static_cast<size_t>(c)].Char.UnicodeChar);
        }

        if (line.find(L"Khach hang") != std::wstring::npos && line.find(wName) != std::wstring::npos)
        {
            foundName = true;
            size_t posBorder = line.rfind(L'\u2551');
            if (posBorder != std::wstring::npos)
            {
                colRightName = static_cast<int>(posBorder);
            }
        }
        if (line.find(L"Dia chi") != std::wstring::npos && line.find(wAddr) != std::wstring::npos)
        {
            foundAddr = true;
            size_t posBorder = line.rfind(L'\u2551');
            if (posBorder != std::wstring::npos)
            {
                colRightAddr = static_cast<int>(posBorder);
            }
        }
        if (line.find(L"So dien thoai") != std::wstring::npos && line.find(L"0987654321") != std::wstring::npos)
        {
            size_t posBorder = line.rfind(L'\u2551');
            if (posBorder != std::wstring::npos)
            {
                colRightPhone = static_cast<int>(posBorder);
            }
        }
    }

    // Xac nhan dat hang va thoat sach
    sendWideLine(hIn, L"c");
    Sleep(250);
    sendWideLine(hIn, L"k");
    DWORD waitRes = WaitForSingleObject(pi.hProcess, 4000);
    DWORD exitCode = 999;
    if (waitRes == WAIT_OBJECT_0)
    {
        GetExitCodeProcess(pi.hProcess, &exitCode);
    }
    else
    {
        TerminateProcess(pi.hProcess, 1);
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    int err = 0;
    if (!foundName) err |= 4;
    if (!foundAddr) err |= 8;
    if (colRightName < 0 || colRightAddr < 0 || colRightPhone < 0 ||
        colRightName != colRightPhone || colRightAddr != colRightPhone)
    {
        err |= 16;
    }
    if (exitCode != 0) err |= 32;
    return err;
}

int main(int argc, char** argv)
{
    if (argc < 4)
    {
        return 99;
    }
    int r437 = runCase(argv[1], argv[2], 437);
    if (r437 != 0)
    {
        return r437;
    }
    int r65001 = runCase(argv[1], argv[3], 65001);
    if (r65001 != 0)
    {
        return 100 + r65001;
    }
    return 0;
}
'@
    [System.IO.File]::WriteAllText($HarnessCpp, $HarnessCode, (New-Object System.Text.UTF8Encoding($false)))
    $HBuild = & g++ -std=c++11 $HarnessCpp -o $HarnessExe 2>&1
    if ($LASTEXITCODE -ne 0) { throw "Build harness that bai:`n$HBuild" }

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

    $Work437 = Join-Path $TempDir "work437"
    $Work65001 = Join-Path $TempDir "work65001"
    foreach ($W in @($Work437, $Work65001)) {
        $WData = Join-Path $W "DuLieu"
        New-Item -ItemType Directory -Path $WData -Force | Out-Null
        [System.IO.File]::WriteAllText((Join-Path $WData "HangHoa.txt"), $FixtureHH + "`n", $Utf8NoBom)
        [System.IO.File]::WriteAllText((Join-Path $WData "DonHang.txt"), $FixtureDH + "`n", $Utf8NoBom)
        [System.IO.File]::WriteAllText((Join-Path $WData "Admin.txt"), $FixtureAD + "`n", $Utf8NoBom)
    }

    & $HarnessExe $ExePath $Work437 $Work65001
    if ($LASTEXITCODE -ne 0) {
        throw "Kiem tra Console UTF-8 that bai (code=${LASTEXITCODE}: +100=CP65001, 4=ThieuTen, 8=ThieuDiaChi, 16=LechVienPhai, 32=ExitCode)"
    }

    $ExpectedName = "Thi$([char]0x1EC7)n Ph$([char]0x00FA)c"
    $ExpectedAddr = "25 nguy$([char]0x1EC5)n tr$([char]0x00E3)i"
    $ExpectedLinePart = "3|$ExpectedName|$ExpectedAddr|0987654321|"

    foreach ($W in @($Work437, $Work65001)) {
        $DhPath = Join-Path $W "DuLieu\DonHang.txt"
        $DhContent = [System.IO.File]::ReadAllText($DhPath, $Utf8NoBom)
        if ($DhContent.IndexOf($ExpectedLinePart) -lt 0) {
            throw "File DonHang.txt tai $W khong luu dung UTF-8:`n$DhContent"
        }

        # Khoi dong lai app doc DonHang.txt co ten & dia chi tieng Viet co dau
        $Psi = New-Object System.Diagnostics.ProcessStartInfo
        $Psi.FileName = $ExePath
        $Psi.WorkingDirectory = $W
        $Psi.UseShellExecute = $false
        $Psi.RedirectStandardInput = $true
        $Psi.RedirectStandardOutput = $true
        $Psi.RedirectStandardError = $true
        $Psi.StandardOutputEncoding = [System.Text.Encoding]::UTF8
        $Psi.StandardErrorEncoding = [System.Text.Encoding]::UTF8
        $Proc = [System.Diagnostics.Process]::Start($Psi)
        $Writer = New-Object System.IO.StreamWriter($Proc.StandardInput.BaseStream, $Utf8NoBom)
        $Writer.Write("`n0`n")
        $Writer.Flush()
        $Writer.Close()
        $OutReload = $Proc.StandardOutput.ReadToEnd()
        if (-not $Proc.WaitForExit(10000)) { $Proc.Kill(); throw "Reload bi treo!" }
        if ($OutReload -match "dong sai dinh dang") {
            throw "Doc lai DonHang.txt chua ten/dia chi co dau bao loi:`n$OutReload"
        }
    }

    Write-Host "PASS: console_utf8_dat_hang_test.ps1 (CP437 & CP65001: ten co dau + dia chi co dau + vien khung thang hang + luu/doc DonHang.txt UTF-8)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
