#include "Layout.hpp"
#include "src/desktop/DesktopTypes.hpp"
#include "src/layout/IHyprLayout.hpp"

#define PADDING     20
#define LAYOUT_NAME "Accordion"

void Layout::onWindowCreatedTiling(PHLWINDOW window, eDirection direction) {
    ;
}

void Layout::onWindowRemovedTiling(PHLWINDOW window) {
    ;
}

bool Layout::isWindowTiled(PHLWINDOW window) {
    return true;
}

void Layout::recalculateMonitor(const MONITORID& monitor) {
    ;
}

void Layout::recalculateWindow(PHLWINDOW window) {
    ;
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
    ;
}
