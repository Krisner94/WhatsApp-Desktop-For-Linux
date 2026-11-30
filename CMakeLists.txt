
cmake_minimum_required(VERSION 3.20)

project(WhatsAppLinux
        VERSION 1.0.0
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)

pkg_check_modules(WEBKIT REQUIRED IMPORTED_TARGET
        gtk+-3.0
        webkit2gtk-4.1
)

pkg_check_modules(AYATANA REQUIRED IMPORTED_TARGET
        ayatana-appindicator3-0.1
)

add_subdirectory(third_party/webview)

add_executable(whatsapp
        main.cpp
        Tray/SystemTray.cpp
        Tray/SystemTray.h
)

target_link_libraries(whatsapp PRIVATE
        webview::core
        PkgConfig::WEBKIT
        PkgConfig::AYATANA
)

# Instala o executável em /usr/bin
install(
        TARGETS whatsapp
        RUNTIME DESTINATION bin
)

# Instala o ícone
install(
        FILES resources/whatsapp.png
        DESTINATION share/whatsapp-linux/icons
)

# Instala o atalho do aplicativo
install(
        FILES packaging/whatsapp-linux.desktop
        DESTINATION share/applications
)

# Instala o ícone no tema padrão do Linux
install(
        FILES resources/whatsapp.png
        DESTINATION share/icons/hicolor/256x256/apps
        RENAME whatsapp.png
)

# Configuração do pacote Debian
set(CPACK_GENERATOR "DEB")

set(CPACK_PACKAGE_NAME "whatsapp-linux")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_VENDOR "Rhama Krisner")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY
        "Cliente desktop do WhatsApp para Linux"
)
set(CPACK_PACKAGE_CONTACT "Rhama Krisner")

set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Rhama Krisner")
set(CPACK_DEBIAN_PACKAGE_SECTION "net")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")

# Detecta as dependências das bibliotecas compartilhadas
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

include(CPack)
