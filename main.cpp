#include <hyprland/src/plugins/PluginAPI.hpp>
#include <hyprland/src/includes.hpp>

#include "src/Layout.hpp"

APICALL EXPORT std::string PLUGIN_API_VERSION() {
    return HYPRLAND_API_VERSION;
}

static HANDLE                          PHANDLE = nullptr;
UP<Layout>                             g_pLayout;

APICALL EXPORT PLUGIN_DESCRIPTION_INFO PLUGIN_INIT(HANDLE handle) {
    PHANDLE = handle;

#ifndef DEBUG

    const std::string HASH = __hyprland_api_get_hash();

    if (HASH != GIT_COMMIT_HASH) {
        HyprlandAPI::addNotification(PHANDLE, "[layouts] Failure in initialization: Header version mismatch.", CHyprColor{1.0, 0.2, 0.2, 1.0}, 5000);
        throw std::runtime_error("[layouts] Version mismatch");
    }

#endif // !DEBUG
    bool success = true;
    g_pLayout    = makeUnique<Layout>();
    HyprlandAPI::addLayout(PHANDLE, "accordion", g_pLayout.get());
    return {"Layout: Accordion", "Adds the accordion layout to hyprland", "Ergon", "0.1"};
}

APICALL EXPORT void PLUGIN_EXIT() {
    HyprlandAPI::removeLayout(PHANDLE, g_pLayout.get());
    g_pLayout.reset();
}
