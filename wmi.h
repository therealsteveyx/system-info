#pragma once
#include <windows.h>
#include <string>
#include <comdef.h>
#include <Wbemidl.h>

#pragma comment(lib, "wbemuuid.lib")

class WMI {
    IWbemLocator* loc = nullptr;
    IWbemServices* svc = nullptr;
public:
    bool Init();
    std::string Get(const wchar_t* query, const wchar_t* prop);
    ~WMI();
};
