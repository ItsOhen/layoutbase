#include "Layout.hpp"
#include "src/layout/IHyprLayout.hpp"
#include "src/desktop/DesktopTypes.hpp"
#include "src/helpers/Monitor.hpp"
#include "src/desktop/Window.hpp"
#include "src/Compositor.hpp"
#include "src/render/Renderer.hpp"

#define PADDING     50
#define LAYOUT_NAME "accordion"

void Workspace::add(PHLWINDOW window) {
    windows.emplace_back(Window{window, CBox{window->m_position, window->m_size}});
    updateAccordion();
}

void Workspace::remove(PHLWINDOW window) {
    windows.erase(std::remove_if(windows.begin(), windows.end(), [window](const auto& w) { return w.handle == window; }), windows.end());
    updateAccordion();
}

void Workspace::update() {
    const auto width  = getSize().w;
    const auto height = getSize().h;
    const auto count  = windows.size();
    int        i      = 0;
    for (auto& w : windows) {
        w.location.w         = width / count;
        w.location.h         = height;
        w.location.x         = w.location.w * i;
        w.handle->m_size     = w.location.size();
        w.handle->m_position = w.location.pos();
        w.handle->updateWindowData();
        *w.handle->m_realPosition = w.location.pos();
        *w.handle->m_realSize     = w.location.size();
        //g_pHyprRenderer->damageWindow(w.handle);
        ++i;
    }
}

void Workspace::updateAccordion() {
    const auto width  = getSize().w;
    const auto height = getSize().h;
    const auto count  = windows.size();
    if (count == 0 || !layout->focusedWindow)
        return;

    const int padding       = PADDING;
    const int focused_index = std::distance(windows.begin(), std::find_if(windows.begin(), windows.end(), [&](const Window& win) { return win.handle == layout->focusedWindow; }));

    int       main_width = (count == 1) ? width : (focused_index == 0 || focused_index == count - 1) ? width - padding : width - 2 * padding;

    for (int i = 0; i < count; ++i) {
        auto& w      = windows[i];
        w.location.h = height;
        w.location.w = main_width;
        w.location.y = 0;

        bool hidden = true;
        if (count == 1) {
            w.location.x = 0;
            hidden       = false;
        } else if (focused_index == 0) {
            if (i == focused_index) {
                w.location.x = 0;
                hidden       = false;
            } else if (i == focused_index + 1) {
                w.location.x = padding;
                hidden       = false;
            } else {
                w.location.x = 0;
            }
        } else if (focused_index == count - 1) {
            if (i == focused_index - 1) {
                w.location.x = 0;
                hidden       = false;
            } else if (i == focused_index) {
                w.location.x = padding;
                hidden       = false;
            } else {
                w.location.x = padding;
            }
        } else {
            if (i == focused_index - 1) {
                w.location.x = 0;
                hidden       = false;
            } else if (i == focused_index) {
                w.location.x = padding;
                hidden       = false;
            } else if (i == focused_index + 1) {
                w.location.x = padding * 2;
                hidden       = false;
            } else {
                w.location.x = padding;
            }
        }

        w.handle->setHidden(hidden);
        w.handle->m_position      = w.location.pos();
        w.handle->m_size          = w.location.size();
        *w.handle->m_realPosition = w.location.pos();
        *w.handle->m_realSize     = w.location.size();
        w.handle->updateWindowData();
    }
}

CBox const Workspace::getSize() {
    const auto m = monitor.get();
    if (!m)
        return {};
    return CBox(m->m_reservedTopLeft, m->m_size - m->m_reservedTopLeft - m->m_reservedBottomRight);
}

void Layout::onWindowCreatedTiling(PHLWINDOW window, eDirection direction) {
    auto workspace = std::ranges::find_if(workspaces, [window](const auto& w) { return w.workspace == window->m_workspace; });
    if (workspace == workspaces.end()) {
        workspaces.emplace_back(this, window->m_workspace, window->m_monitor.lock());
        workspace = std::prev(workspaces.end());
    }
    workspace->add(window);
}

void Layout::onWindowRemovedTiling(PHLWINDOW window) {
    auto workspace = std::ranges::find_if(workspaces, [window](const auto& w) { return w.workspace == window->m_workspace; });
    if (workspace != workspaces.end()) {
        workspace->remove(window);
    }
}

bool Layout::isWindowTiled(PHLWINDOW window) {
    return true;
}

void Layout::recalculateMonitor(const MONITORID& monitorid) {
    const auto monitor   = g_pCompositor->getMonitorFromID(monitorid);
    const auto workspace = std::ranges::find_if(workspaces, [monitor](const auto& w) { return w.monitor == monitor; });
    if (workspace != workspaces.end()) {
        workspace->updateAccordion();
    }
}

void Layout::recalculateWindow(PHLWINDOW window) {
    const auto workspace = std::ranges::find_if(workspaces, [window](const auto& w) { return w.workspace == window->m_workspace; });
    if (workspace != workspaces.end()) {
        workspace->updateAccordion();
    }
}

void Layout::onBeginDragWindow() {
    ;
}

void Layout::resizeActiveWindow(const Vector2D& size, eRectCorner corner, PHLWINDOW pWindow) {
    ;
}

void Layout::fullscreenRequestForWindow(PHLWINDOW pWindow, const eFullscreenMode CURRENT_EFFECTIVE_MODE, const eFullscreenMode EFFECTIVE_MODE) {
    ;
}

std::any Layout::layoutMessage(SLayoutMessageHeader header, std::string message) {
    return {};
}

SWindowRenderLayoutHints Layout::requestRenderHints(PHLWINDOW window) {
    return {};
}

void Layout::switchWindows(PHLWINDOW window, PHLWINDOW other) {
    ;
}

void Layout::moveWindowTo(PHLWINDOW window, const std::string& dir, bool silent) {
    ;
}

void Layout::alterSplitRatio(PHLWINDOW window, float ratio, bool silent) {
    ;
}

std::string Layout::getLayoutName() {
    return LAYOUT_NAME;
};

void Layout::replaceWindowDataWith(PHLWINDOW from, PHLWINDOW to) {
    ;
}

Vector2D Layout::predictSizeForNewWindowTiled() {
    return {};
}

void Layout::onEnable() {
    ;
}
void Layout::onDisable() {
    ;
}
void Layout::onWindowFocusChange(PHLWINDOW window) {
    focusedWindow = window;
    recalculateWindow(window);
}
