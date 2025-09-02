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
    const int count = windows.size();
    if (count == 0 || !layout->focusedWindow)
        return;

    const double padding = PADDING;

    auto         it = std::find_if(windows.begin(), windows.end(), [&](const Window& win) { return win.handle == layout->focusedWindow; });
    if (it == windows.end())
        return;
    const int    focused_index = std::distance(windows.begin(), it);

    const auto   fullSize  = getSize();
    const double mainWidth = fullSize.w;

    for (int i = 0; i < count; ++i) {
        auto&     w   = windows[i];
        const int rel = i - focused_index;

        w.location     = fullSize;
        CBox clickable = w.location;

        if (count == 1) {
            w.location.w = mainWidth;
            clickable    = w.location;
            w.handle->setHidden(false);

        } else if (rel == -1) {
            clickable.x  = fullSize.x;
            clickable.w  = padding;
            w.location.w = mainWidth - padding * 2;
            w.handle->setHidden(false);

        } else if (rel == 0) {
            if (focused_index == 0) {
                w.location.w = mainWidth - padding;
                clickable    = w.location;
            } else if (focused_index == count - 1) {
                w.location.x += padding;
                w.location.w = mainWidth - padding;
                clickable    = w.location;
            } else {
                w.location.x += padding;
                w.location.w = mainWidth - padding * 2;
                clickable    = w.location;
            }
            w.handle->setHidden(false);

        } else if (rel == 1) {
            clickable.x  = fullSize.x + mainWidth - padding;
            clickable.w  = padding;
            w.location.x = fullSize.x + padding * 2;
            w.location.w = mainWidth - padding * 2;
            w.handle->setHidden(false);

        } else {
            w.handle->setHidden(true);
        }

        if (!w.handle->isHidden()) {
            w.handle->m_position = clickable.pos();
            w.handle->m_size     = clickable.size();

            *w.handle->m_realPosition = w.location.pos();
            *w.handle->m_realSize     = w.location.size();

            w.handle->updateWindowData();
        }
    }
}

CBox Workspace::applyConstraints(const CBox& baseBox) const {
    CBox translatedBox = baseBox;
    translatedBox.translate(monitor->m_reservedTopLeft);

    CBox usable{Vector2D(0, 0), monitor->m_size - monitor->m_reservedTopLeft - monitor->m_reservedBottomRight};

    CBox result = translatedBox.intersection(usable);

    // 4. Apply gaps out
    static auto gapsOutCfg = CConfigValue<Hyprlang::CUSTOMTYPE>("general:gaps_out");
    auto*       gapsOut    = (CCssGapData*)(gapsOutCfg.ptr())->getData();

    result.translate({(double)gapsOut->m_left, (double)gapsOut->m_top});
    result.w -= (gapsOut->m_left + gapsOut->m_right);
    result.h -= (gapsOut->m_top + gapsOut->m_bottom);

    result.noNegativeSize();

    return result;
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
    if (!window)
        return;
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
    IHyprLayout::onWindowFocusChange(window);
    focusedWindow = window;
    recalculateWindow(window);
}
