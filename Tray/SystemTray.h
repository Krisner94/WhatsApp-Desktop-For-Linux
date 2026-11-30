#ifndef SYSTEM_TRAY_H
#define SYSTEM_TRAY_H

#include <functional>
#include <libayatana-appindicator/app-indicator.h>

class SystemTray {
public:
    SystemTray(
        std::function<void()> onShow,
        std::function<void()> onQuit
    );

    ~SystemTray();

    SystemTray(const SystemTray&) = delete;
    SystemTray& operator=(const SystemTray&) = delete;

    void initialize();

private:
    AppIndicator* indicator = nullptr;

    std::function<void()> onShowCallback;
    std::function<void()> onQuitCallback;

    void createMenu();
};

#endif