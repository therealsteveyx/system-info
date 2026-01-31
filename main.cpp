#include "utils.h"
#include "wmi.h"
#include "security.h"
#include "hardware.h"
#include "display.h"

int main() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleTitleA("System Info");
    system("cls");

    WMI wmi;
    if (!wmi.Init()) return 1;

    Header();

    Section("MOTHERBOARD");
    Info("Manufacturer", wmi.Get(L"SELECT Manufacturer FROM Win32_BaseBoard", L"Manufacturer"));
    Info("Model", wmi.Get(L"SELECT Product FROM Win32_BaseBoard", L"Product"));
    Info("Serial", wmi.Get(L"SELECT SerialNumber FROM Win32_BaseBoard", L"SerialNumber"));
    std::cout << "\n";

    Section("SECURITY");
    Status("Secure Boot", SecureBoot());
    Status("TPM", TPM());
    Status("VT-x", VTx());
    Status("Hyper-V", HyperV());
    Status("IOMMU", IOMMU());
    std::cout << "\n";

    Section("IDENTIFIERS");
    Info("HWID", HWID());
    Info("UUID", wmi.Get(L"SELECT UUID FROM Win32_ComputerSystemProduct", L"UUID"));
    Info("MAC", MAC());
    std::cout << "\n";

    Section("HARDWARE");
    Info("CPU", CPU());
    Info("RAM", RAM());
    Info("GPU", wmi.Get(L"SELECT Name FROM Win32_VideoController", L"Name"));
    std::cout << "\n";

    Section("DISPLAY");
    Info("Resolution", Resolution());
    Info("Refresh Rate", RefreshRate());
    Info("Monitors", std::to_string(MonitorCount()));
    Info("GPU Driver", GPUDriver(wmi));
    std::cout << "\n";

    Color(8);
    std::cout << "   Press any key to exit...";
    Color(7);
    system("pause >nul");
    return 0;
}
