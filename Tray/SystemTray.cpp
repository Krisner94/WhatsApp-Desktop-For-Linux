#include "SystemTray.h"

#include <utility>

SystemTray::SystemTray(
    std::function<void()> onShow,
    std::function<void()> onQuit
) :
    onShowCallback(std::move(onShow)),
    onQuitCallback(std::move(onQuit)) {}

SystemTray::~SystemTray() {
    if (indicator) {
        g_object_unref(indicator);
        indicator = nullptr;
    }
}

void SystemTray::initialize() {
    indicator = app_indicator_new(
        "whatsapp-linux",
        "network-transmit-receive",
        APP_INDICATOR_CATEGORY_APPLICATION_STATUS
    );

    if (!indicator) {
        return;
    }

    gchar* iconPath = g_build_filename(
        g_get_user_data_dir(),
        "whatsapp-linux",
        "icons",
        nullptr
    );

    app_indicator_set_icon_theme_path(indicator, iconPath);
    app_indicator_set_icon(indicator, "whatsapp");

    g_free(iconPath);

    createMenu();

    app_indicator_set_status(
        indicator,
        APP_INDICATOR_STATUS_ACTIVE
    );
}

void SystemTray::createMenu() {
    GtkWidget* menu = gtk_menu_new();

    // Opção: Abrir WhatsApp
    GtkWidget* openItem = gtk_menu_item_new_with_label("Abrir WhatsApp");

    g_signal_connect(
        openItem,
        "activate",
        G_CALLBACK(+[](GtkMenuItem*, gpointer data) {
            auto* self = static_cast<SystemTray*>(data);

            if (self->onShowCallback) {
                self->onShowCallback();
            }
        }),
        this
    );

    gtk_menu_shell_append(
        GTK_MENU_SHELL(menu),
        openItem
    );

    // Separador
    GtkWidget* separator = gtk_separator_menu_item_new();

    gtk_menu_shell_append(
        GTK_MENU_SHELL(menu),
        separator
    );

    // Opção: Sair
    GtkWidget* quitItem = gtk_menu_item_new_with_label("Sair");

    g_signal_connect(
        quitItem,
        "activate",
        G_CALLBACK(+[](GtkMenuItem*, gpointer data) {
            auto* self = static_cast<SystemTray*>(data);

            if (self->onQuitCallback) {
                self->onQuitCallback();
            }
        }),
        this
    );

    gtk_menu_shell_append(
        GTK_MENU_SHELL(menu),
        quitItem
    );

    gtk_widget_show_all(menu);

    app_indicator_set_menu(
        indicator,
        GTK_MENU(menu)
    );
}