#include "webview.h"
#include "Tray/SystemTray.h"

#include <gtk/gtk.h>

int main() {
    webview::webview app(false, nullptr);

    SystemTray tray(
        [&app]() {
            auto window = app.window();

            if (!window.ok()) {
                return;
            }

            auto *gtkWindow = static_cast<GtkWidget *>(window.value());

            gtk_widget_show_all(gtkWindow);
            gtk_window_present(GTK_WINDOW(gtkWindow));
        },
        [&app]() {
            app.terminate();
        }
    );

    tray.initialize();

    app.set_title("WhatsApp");
    app.set_size(1200, 800, WEBVIEW_HINT_NONE);
    app.navigate("https://web.whatsapp.com");

    app.run();

    return 0;
}
