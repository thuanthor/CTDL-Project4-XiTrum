# Kiem thu WinAPI Console that: nhan ESC tai User va Password thoat ngay khong can them Enter
$ErrorActionPreference = "Stop"

$Root = Split-Path -Parent $PSScriptRoot
$TempDir = Join-Path ([System.IO.Path]::GetTempPath()) ("xitrum_esc_test_" + [Guid]::NewGuid().ToString("N"))

try {
    New-Item -ItemType Directory -Path $TempDir -Force | Out-Null
    $ExePath = Join-Path $TempDir "main_test.exe"
    $HarnessExe = Join-Path $TempDir "esc_harness.exe"
    $HarnessCpp = Join-Path $TempDir "esc_harness.cpp"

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
#include <cstring>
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

static void sendTextEnter(HANDLE hIn, const char* s)
{
    for (size_t i = 0; s[i] != '\0'; ++i)
    {
        sendKey(hIn, 0, static_cast<WCHAR>(static_cast<unsigned char>(s[i])));
    }
    sendKey(hIn, VK_RETURN, L'\r');
}

static bool testEscCase(const std::string& exePath, const std::string& workDir, bool atPassword)
{
    FreeConsole();
    if (!AllocConsole())
    {
        return false;
    }
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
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
        return false;
    }

    Sleep(300);
    sendKey(hIn, VK_RETURN, L'\r'); // bat dau
    Sleep(250);
    sendTextEnter(hIn, "4");        // Quan li -> Dang nhap
    Sleep(300);

    if (atPassword)
    {
        sendTextEnter(hIn, "admin");
        Sleep(200);
        sendKey(hIn, 0, L'a');
        Sleep(100);
        sendKey(hIn, VK_ESCAPE, 27); // ESC tai Password (KHONG gui them Enter)
    }
    else
    {
        sendKey(hIn, 0, L'a');
        Sleep(100);
        sendKey(hIn, VK_ESCAPE, 27); // ESC tai User (KHONG gui them Enter)
    }

    DWORD waitRes = WaitForSingleObject(pi.hProcess, 3000);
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
    return (waitRes == WAIT_OBJECT_0 && exitCode == 0);
}

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        return 2;
    }
    bool okUser = testEscCase(argv[1], argv[2], false);
    bool okPass = testEscCase(argv[1], argv[2], true);
    if (!okUser || !okPass)
    {
        return (okUser ? 0 : 10) + (okPass ? 0 : 20);
    }
    return 0;
}
'@
    [System.IO.File]::WriteAllText($HarnessCpp, $HarnessCode, (New-Object System.Text.UTF8Encoding($false)))
    $HBuild = & g++ -std=c++11 $HarnessCpp -o $HarnessExe 2>&1
    if ($LASTEXITCODE -ne 0) { throw "Build harness that bai:`n$HBuild" }

    & $HarnessExe $ExePath $TempDir
    if ($LASTEXITCODE -ne 0) {
        throw "ESC khong thoat ngay khong can Enter (code=$LASTEXITCODE)"
    }

    Write-Host "PASS: dang_nhap_esc_test.ps1 (ESC tai User va Password thoat ngay khong can Enter)"
}
finally {
    if (Test-Path $TempDir) {
        Remove-Item -LiteralPath $TempDir -Recurse -Force -ErrorAction SilentlyContinue
    }
}
