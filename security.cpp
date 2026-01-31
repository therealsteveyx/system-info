#include "security.h"
#include <windows.h>
#include <comdef.h>
#include <Wbemidl.h>
#include <intrin.h>

bool SecureBoot() {
    HKEY key;
    DWORD val = 0, size = sizeof(DWORD);
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\SecureBoot\\State", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        RegQueryValueExA(key, "UEFISecureBootEnabled", NULL, NULL, (LPBYTE)&val, &size);
        RegCloseKey(key);
        return val == 1;
    }

    BYTE buf;
    DWORD ret = GetFirmwareEnvironmentVariableA("SecureBoot", "{8be4df61-93ca-11d2-aa0d-00e098032b8c}", &buf, 1);
    if (ret > 0) return buf == 1;

    return false;
}

bool TPM() {
    IWbemLocator* loc = nullptr;
    IWbemServices* svc = nullptr;
    bool result = false;

    if (SUCCEEDED(CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID*)&loc))) {
        if (SUCCEEDED(loc->ConnectServer(_bstr_t(L"ROOT\\CIMV2\\Security\\MicrosoftTpm"), NULL, NULL, 0, NULL, 0, 0, &svc))) {
            CoSetProxyBlanket(svc, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);

            IEnumWbemClassObject* enumerator = nullptr;
            if (SUCCEEDED(svc->ExecQuery(bstr_t("WQL"), bstr_t("SELECT * FROM Win32_Tpm"), WBEM_FLAG_FORWARD_ONLY, NULL, &enumerator))) {
                IWbemClassObject* obj = nullptr;
                ULONG ret = 0;
                if (enumerator->Next(WBEM_INFINITE, 1, &obj, &ret) == S_OK) {
                    VARIANT vt;
                    VariantInit(&vt);
                    if (SUCCEEDED(obj->Get(L"IsEnabled_InitialValue", 0, &vt, 0, 0)) && vt.vt == VT_BOOL) {
                        result = vt.boolVal == VARIANT_TRUE;
                    }
                    VariantClear(&vt);
                    obj->Release();
                }
                enumerator->Release();
            }
            svc->Release();
        }
        loc->Release();
    }
    return result;
}

bool VTx() {
    int info[4];
    __cpuid(info, 1);
    return (info[2] & (1 << 5)) != 0;
}

bool HyperV() {
    HKEY key;
    DWORD val = 0, size = sizeof(DWORD);

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Services\\vmms", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        if (RegQueryValueExA(key, "Start", NULL, NULL, (LPBYTE)&val, &size) == ERROR_SUCCESS) {
            RegCloseKey(key);
            if (val == 2 || val == 3) return true;
        }
        RegCloseKey(key);
    }

    int info[4];
    __cpuid(info, 1);
    return (info[2] & (1 << 31)) != 0;
}

bool IOMMU() {
    HKEY key;
    DWORD val = 0, size = sizeof(DWORD);

    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SYSTEM\\CurrentControlSet\\Control\\DeviceGuard", 0, KEY_READ, &key) == ERROR_SUCCESS) {
        if (RegQueryValueExA(key, "EnableVirtualizationBasedSecurity", NULL, NULL, (LPBYTE)&val, &size) == ERROR_SUCCESS) {
            RegCloseKey(key);
            if (val == 1) return true;
        }
        RegCloseKey(key);
    }

    DWORD tableSize = GetSystemFirmwareTable('ACPI', 'RAMD', NULL, 0);
    if (tableSize > 0) return true;

    tableSize = GetSystemFirmwareTable('ACPI', 'SRVI', NULL, 0);
    if (tableSize > 0) return true;

    return false;
}
