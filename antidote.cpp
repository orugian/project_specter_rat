#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <tchar.h>

void KillProcessByName(const TCHAR* name) {
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32 pe32;
    pe32.dwSize = sizeof(PROCESSENTRY32);
    if (Process32First(hSnapshot, &pe32)) {
        do {
            if (_tcscmp(pe32.szExeFile, name) == 0) {
                HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, 0, pe32.th32ProcessID);
                if (hProcess != NULL) {
                    TerminateProcess(hProcess, 0);
                    CloseHandle(hProcess);
                    std::cout << "[+] Terminated PID: " << pe32.th32ProcessID << std::endl;
                }
            }
        } while (Process32Next(hSnapshot, &pe32));
    }
    CloseHandle(hSnapshot);
}

int main() {
    std::cout << "[*] Scanning for Specter instances..." << std::endl;
    KillProcessByName(_T("powershell.exe"));
    std::cout << "[*] System cleaned." << std::endl;
    return 0;
}
