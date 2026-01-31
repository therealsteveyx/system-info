#include "wmi.h"

bool WMI::Init() {
    CoInitializeEx(0, COINIT_MULTITHREADED);
    CoInitializeSecurity(NULL, -1, NULL, NULL, RPC_C_AUTHN_LEVEL_DEFAULT, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE, NULL);
    if (FAILED(CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&loc))) return false;
    if (FAILED(loc->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), NULL, NULL, 0, NULL, 0, 0, &svc))) return false;
    CoSetProxyBlanket(svc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);
    return true;
}

std::string WMI::Get(const wchar_t* query, const wchar_t* prop) {
    IEnumWbemClassObject* enumerator = nullptr;
    if (FAILED(svc->ExecQuery(bstr_t("WQL"), bstr_t(query), WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &enumerator))) return "N/A";

    IWbemClassObject* obj = nullptr;
    ULONG ret = 0;
    std::string result = "N/A";

    if (enumerator->Next(WBEM_INFINITE, 1, &obj, &ret) == S_OK) {
        VARIANT vt;
        VariantInit(&vt);
        if (SUCCEEDED(obj->Get(prop, 0, &vt, 0, 0)) && vt.vt == VT_BSTR && vt.bstrVal) {
            result = _bstr_t(vt.bstrVal);
        }
        VariantClear(&vt);
        obj->Release();
    }
    enumerator->Release();
    return result;
}

WMI::~WMI() {
    if (svc) svc->Release();
    if (loc) loc->Release();
    CoUninitialize();
}
