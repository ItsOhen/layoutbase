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

    const auto   fullSize = getSize();
    const double W        = fullSize.w;
    const double H        = fullSize.h;
    const double PAD      = PADDING;

    auto         apply = [&](Window& w, const CBox& loc, const CBox& click) {
        w.location = loc;
        w.handle->setHidden(false);
        w.handle->m_position      = click.pos();
        w.handle->m_size          = click.size();
        *w.handle->m_realPosition = loc.pos();
        *w.handle->m_realSize     = loc.size();
        w.handle->updateWindowData();
        w.handle->updateWindowDecos();
    };

    if (count == 1) {
        apply(windows[0], fullSize, fullSize);
        return;
    }

    auto it = std::find_if(windows.begin(), windows.end(), [&](const Window& w) { return w.handle == layout->focusedWindow; });

    if (it == windows.end())
        return;
    const int focusedIndex = std::distance(windows.begin(), it);

    for (int i = 0; i < count; ++i) {
        auto& w   = windows[i];
        int   rel = i - focusedIndex;

        if (rel < -1 || rel > 1) {
            w.handle->setHidden(true);
            continue;
        }

        const bool   hasLeft  = focusedIndex > 0;
        const bool   hasRight = focusedIndex < count - 1;

        const double leftPad  = (rel == 0 && hasLeft) ? PAD : 0;
        const double rightPad = (rel == 0 && hasRight) ? PAD : 0;

        // Real location for renderer
        CBox loc;
        loc.x = fullSize.x + (rel == 1 ? 2 * PAD : leftPad);
        loc.y = fullSize.y;
        loc.w = (rel == 0) ? W - leftPad - rightPad : W - 2 * PAD;
        loc.h = H;

        // Clickable strip
        CBox click = fullSize;
        click.x    = std::clamp(fullSize.x + (rel == -1 ? 0 : (rel == 0 ? leftPad : W - PAD)), fullSize.x, fullSize.x + W);
        click.w    = std::clamp((rel == 0) ? W - leftPad - rightPad : PAD, 0.0, W);

        apply(w, loc, click);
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
    g_pCompositor->focusWindow(window);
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
