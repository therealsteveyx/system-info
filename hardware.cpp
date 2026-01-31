#include "hardware.h"
#include <windows.h>
#include <intrin.h>
#include <iphlpapi.h>
#include <sstream>
#include <iomanip>

#pragma comment(lib, "iphlpapi.lib")

std::string HWID() {
    DWORD serial = 0;
    GetVolumeInformationA("C:\\", NULL, 0, &serial, NULL, NULL, NULL, 0);
    char name[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD size = sizeof(name);
    GetComputerNameA(name, &size);

    unsigned int hash = 0;
    for (int i = 0; name[i]; i++) hash = hash * 31 + name[i];

    std::stringstream ss;
    ss << std::hex << std::uppercase << std::setfill('0') << std::setw(8) << serial << "-" << std::setw(8) << hash;
    return ss.str();
}

std::string CPU() {
    int info[4];
    char brand[48] = {0};
    __cpuid(info, 0x80000002); memcpy(brand, info, 16);
    __cpuid(info, 0x80000003); memcpy(brand + 16, info, 16);
    __cpuid(info, 0x80000004); memcpy(brand + 32, info, 16);
    std::string s(brand);
    size_t start = s.find_first_not_of(" ");
    return start != std::string::npos ? s.substr(start) : s;
}

std::string RAM() {
    MEMORYSTATUSEX mem;
    mem.dwLength = sizeof(mem);
    GlobalMemoryStatusEx(&mem);
    std::stringstream ss;
    ss << std::fixed << std::setprecision(0) << mem.ullTotalPhys / (1024.0 * 1024.0 * 1024.0) << " GB";
    return ss.str();
}

std::string MAC() {
    IP_ADAPTER_INFO info[16];
    DWORD len = sizeof(info);
    if (GetAdaptersInfo(info, &len) != ERROR_SUCCESS) return "N/A";
    std::stringstream ss;
    ss << std::hex << std::uppercase << std::setfill('0');
    for (int i = 0; i < 6; i++) {
        ss << std::setw(2) << (int)info[0].Address[i];
        if (i < 5) ss << ":";
    }
    return ss.str();
}
