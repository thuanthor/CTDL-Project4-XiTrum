# Kiem thu WinAPI Console that: mau man hinh dang nhap (REQ-UI-01) va ma hoa '*' + Backspace
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_login_ui_test_" + [Guid]::NewGuid().ToString("N"))

try {
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "main_test.exe"
    $HarnessExe = Join-Path $TempDir "login_ui_harness.exe"
    $HarnessCpp = Join-Path $TempDir "login_ui_harness.cpp"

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

    $DataDir = Join-Path $TempDir "DuLieu"
    New-Item -ItemType Directory -Path $DataDir -Force | Out-Null
    $Utf8NoBom = New-Object System.Text.UTF8Encoding($false)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "HangHoa.txt"), "A001|Ao thun nam|Viet Nam|Den|150000|10/10/2026|50`n", $Utf8NoBom)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "DonHang.txt"), "#NEXT|1`n", $Utf8NoBom)
    [System.IO.File]::WriteAllText((Join-Path $DataDir "Admin.txt"), "admin|admin123`nuser1|12345678`n", $Utf8NoBom)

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
    Sleep(25);
}

static void sendText(HANDLE hIn, const char* s)
{
    for (size_t i = 0; s[i] != '\0'; ++i)
    {
        sendKey(hIn, 0, static_cast<WCHAR>(static_cast<unsigned char>(s[i])));
    }
}

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        return 2;
    }
    FreeConsole();
    if (!AllocConsole())
    {
        return 3;
    }
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    std::string cmd = std::string("\"") + argv[1] + "\"";
    std::vector<char> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back('\0');

    if (!CreateProcessA(NULL, &cmdBuf[0], NULL, NULL, TRUE, 0, NULL, argv[2], &si, &pi))
    {
        return 4;
    }

    Sleep(300);
    sendKey(hIn, VK_RETURN, L'\r'); // bat dau
    Sleep(250);
    sendText(hIn, "4");
    sendKey(hIn, VK_RETURN, L'\r'); // Quan li -> Dang nhap
    Sleep(300);

    sendText(hIn, "admin");
    sendKey(hIn, VK_RETURN, L'\r');
    Sleep(200);
    sendText(hIn, "admin1239");
    sendKey(hIn, VK_BACK, L'\b');   // Backspace xoa ky tu '9' -> con dung 8 dau '*'
    Sleep(250);

    // Chup bo dem console truoc khi nhan Enter
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hOut, &csbi);
    SHORT width = csbi.dwSize.X;
    SHORT rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    std::vector<CHAR_INFO> buf(static_cast<size_t>(width) * static_cast<size_t>(rows));
    COORD bufSize = {width, rows};
    COORD bufCoord = {0, 0};
    SMALL_RECT readRect = csbi.srWindow;
    ReadConsoleOutputW(hOut, &buf[0], bufSize, bufCoord, &readRect);

    bool okTitleYellow = false;
    bool okBorderYellow = false;
    bool okUserGreen = false;
    bool okPassGreen = false;
    bool okMasked = false;
    bool leakedPlain = false;

    for (SHORT r = 0; r < rows; ++r)
    {
        std::string line;
        for (SHORT c = 0; c < width; ++c)
        {
            WCHAR ch = buf[r * width + c].Char.UnicodeChar;
            line.push_back((ch >= 32 && ch < 127) ? static_cast<char>(ch) : ' ');
        }
        size_t posTitle = line.find("DANG NHAP HE THONG");
        if (posTitle != std::string::npos)
        {
            WORD fgTitle = buf[r * width + posTitle].Attributes & 0x0F;
            okTitleYellow = (fgTitle == 14);
            size_t posStar = line.find('*');
            if (posStar != std::string::npos)
            {
                WORD fgStar = buf[r * width + posStar].Attributes & 0x0F;
                okBorderYellow = (fgStar == 14);
            }
        }
        size_t posUser = line.find("User     :");
        if (posUser != std::string::npos)
        {
            WORD fgUser = buf[r * width + posUser].Attributes & 0x0F;
            okUserGreen = (fgUser == 10);
        }
        size_t posPass = line.find("Password :");
        if (posPass != std::string::npos)
        {
            WORD fgPass = buf[r * width + posPass].Attributes & 0x0F;
            okPassGreen = (fgPass == 10);
            if (line.find("Password : ******** ") != std::string::npos)
            {
                okMasked = true;
            }
            if (line.find("admin123") != std::string::npos)
            {
                leakedPlain = true;
            }
        }
    }

    // Hoan tat dang nhap va thoat sach
    sendKey(hIn, VK_RETURN, L'\r');
    Sleep(250);
    sendKey(hIn, VK_RETURN, L'\r'); // tamDung sau dang nhap
    Sleep(250);
    sendText(hIn, "0");
    sendKey(hIn, VK_RETURN, L'\r'); // dang xuat
    Sleep(200);
    sendText(hIn, "0");
    sendKey(hIn, VK_RETURN, L'\r'); // thoat
    WaitForSingleObject(pi.hProcess, 4000);
    DWORD exitCode = 999;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    int err = 0;
    if (!okTitleYellow) err |= 1;
    if (!okBorderYellow) err |= 2;
    if (!okUserGreen) err |= 4;
    if (!okPassGreen) err |= 8;
    if (!okMasked) err |= 16;
    if (leakedPlain) err |= 32;
    if (exitCode != 0) err |= 64;
    return err;
}
'@
    [System.IO.File]::WriteAllText($HarnessCpp, $HarnessCode, (New-Object System.Text.UTF8Encoding($false)))
    $HBuild = & g++ -std=c++11 $HarnessCpp -o $HarnessExe 2>&1
    if ($LASTEXITCODE -ne 0) { throw "Build harness that bai:`n$HBuild" }

    & $HarnessExe $ExePath $TempDir
    if ($LASTEXITCODE -ne 0) {
        throw "Kiem tra UI dang nhap that bai (bitmask=${LASTEXITCODE}: 1=TitleYellow,2=BorderYellow,4=UserGreen,8=PassGreen,16=Masked,32=PlainLeak,64=ExitCode)"
    }

    Write-Host "PASS: dang_nhap_ui_test.ps1 (vien '*' & tieu de vang fg=14, User/Password xanh la fg=10, mat khau '********' + Backspace)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
