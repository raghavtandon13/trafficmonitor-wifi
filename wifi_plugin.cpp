#include "PluginInterface.h"
#include <string>
#include <windows.h>
#include <wlanapi.h>

// -----------------------------
// Global state
// -----------------------------
static std::wstring g_current_ssid = L"--";
static bool g_is_connected = false;

// -----------------------------
// Helper: Convert SSID safely
// -----------------------------
static std::wstring ConvertSSID(const DOT11_SSID &ssid) {
    if (ssid.uSSIDLength == 0) return L"--";

    std::string raw(reinterpret_cast<const char *>(ssid.ucSSID),
                    ssid.uSSIDLength);

    int size = MultiByteToWideChar(CP_UTF8, 0, raw.c_str(), (int)raw.size(),
                                   nullptr, 0);

    if (size > 0) {
        std::wstring wide(size, 0);
        MultiByteToWideChar(CP_UTF8, 0, raw.c_str(), (int)raw.size(), &wide[0],
                            size);
        return wide;
    }

    size = MultiByteToWideChar(CP_ACP, 0, raw.c_str(), (int)raw.size(), nullptr,
                               0);

    if (size > 0) {
        std::wstring wide(size, 0);
        MultiByteToWideChar(CP_ACP, 0, raw.c_str(), (int)raw.size(), &wide[0],
                            size);
        return wide;
    }

    return L"<unknown>";
}

// -----------------------------
// Plugin Item
// -----------------------------
class WiFiSSIDItem : public IPluginItem {
  public:
    const wchar_t *GetItemName() const override { return L"WiFi SSID"; }
    const wchar_t *GetItemId() const override { return L"wifi_ssid"; }
    const wchar_t *GetItemLableText() const override { return L""; }

    const wchar_t *GetItemValueText() const override {
        static std::wstring display;
        if (g_is_connected) display = L"󰤨  " + g_current_ssid + L" ";
        else display = L"󰤭  Disconnected ";
        return display.c_str();
    }

    const wchar_t *GetItemValueSampleText() const override {
        return GetItemValueText();
    }
};

// -----------------------------
// Plugin Implementation
// -----------------------------
class WiFiSSIDPlugin : public ITMPlugin {
  private:
    WiFiSSIDItem m_wifi_item;

  public:
    IPluginItem *GetItem(int index) override {
        if (index == 0) return &m_wifi_item;
        return nullptr;
    }

    void DataRequired() override {
        HANDLE hClient = nullptr;
        DWORD version = 0;
        PWLAN_INTERFACE_INFO_LIST pIfList = nullptr;

        g_current_ssid = L"--";
        g_is_connected = false;

        if (WlanOpenHandle(2, nullptr, &version, &hClient) != ERROR_SUCCESS) {
            g_current_ssid = L"Unavailable";
            return;
        }

        if (WlanEnumInterfaces(hClient, nullptr, &pIfList) != ERROR_SUCCESS) {
            g_current_ssid = L"Error";
            WlanCloseHandle(hClient, nullptr);
            return;
        }

        for (unsigned int i = 0; i < pIfList->dwNumberOfItems; i++) {
            PWLAN_INTERFACE_INFO pIfInfo = &pIfList->InterfaceInfo[i];

            PWLAN_CONNECTION_ATTRIBUTES pConnAttr = nullptr;
            DWORD size = 0;

            if (WlanQueryInterface(hClient, &pIfInfo->InterfaceGuid,
                                   wlan_intf_opcode_current_connection, nullptr,
                                   &size, (PVOID *)&pConnAttr,
                                   nullptr) == ERROR_SUCCESS) {
                if (pConnAttr->isState == wlan_interface_state_connected) {
                    g_current_ssid = ConvertSSID(
                        pConnAttr->wlanAssociationAttributes.dot11Ssid);

                    g_is_connected = true;

                    WlanFreeMemory(pConnAttr);
                    break;
                }

                WlanFreeMemory(pConnAttr);
            }
        }

        if (!g_is_connected) {
            g_current_ssid = L"Disconnected";
        }

        if (pIfList) WlanFreeMemory(pIfList);

        if (hClient) WlanCloseHandle(hClient, nullptr);
    }

    const wchar_t *GetInfo(PluginInfoIndex index) override {
        switch (index) {
        case TMI_NAME:
            return L"WiFi SSID Plugin";
        case TMI_DESCRIPTION:
            return L"Displays current WiFi SSID";
        case TMI_AUTHOR:
            return L"raghavtandon13";
        case TMI_COPYRIGHT:
            return L"Copyright (C) 2026";
        case TMI_VERSION:
            return L"1.0";
        case TMI_URL:
            return L"https://github.com/raghavtandon13";
        default:
            return L"";
        }
    }

    OptionReturn ShowOptionsDialog(void *hParent) override {
        return OR_OPTION_NOT_PROVIDED;
    }

    void OnExtenedInfo(ExtendedInfoIndex, const wchar_t *) override {}
    void OnInitialize(ITrafficMonitor *) override {}
};

// -----------------------------
// Global instance
// -----------------------------
WiFiSSIDPlugin g_plugin;

// -----------------------------
// Export
// -----------------------------
extern "C" __declspec(dllexport) ITMPlugin *TMPluginGetInstance() {
    return &g_plugin;
}
