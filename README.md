# 📶 TrafficMonitor WiFi SSID Plugin

A minimal, clean **WiFi SSID plugin** for TrafficMonitor

> Displays your current WiFi network directly in the status bar with icon-based UI.

## 🖼 Preview

```
󰤨  MyWIFI
```

---

## 🚀 Installation

1. Download or build `wifi_plugin.dll`
2. Move it to:

```
TrafficMonitor/plugins/
```

3. Restart TrafficMonitor
4. Enable the plugin from settings

---

## 🛠 Build (MinGW-w64)

```bash
g++ wifi_plugin.cpp -shared -o wifi_plugin.dll -lwlanapi -lole32
```

### Requirements

- MinGW-w64 (GCC)
- Windows
- TrafficMonitor

---

## 🔤 Font Requirement

To see icons correctly, install a **Nerd Font**:
