#include "display.h"
#include <windows.h>
#include <sstream>

std::string Resolution() {
    int w = GetSystemMetrics(SM_CXSCREEN);
    int h = GetSystemMetrics(SM_CYSCREEN);
    std::stringstream ss;
    ss << w << " x " << h;
    return ss.str();
}

std::string RefreshRate() {
    DEVMODEA dm;
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsA(NULL, ENUM_CURRENT_SETTINGS, &dm)) {
        std::stringstream ss;
        ss << dm.dmDisplayFrequency << " Hz";
        return ss.str();
    }
    return "N/A";
}

int MonitorCount() {
    return GetSystemMetrics(SM_CMONITORS);
}

std::string GPUDriver(WMI& wmi) {
    return wmi.Get(L"SELECT DriverVersion FROM Win32_VideoController", L"DriverVersion");
}
