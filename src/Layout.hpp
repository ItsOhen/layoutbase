#include "src/desktop/DesktopTypes.hpp"
#include <hyprutils/math/Box.hpp>
#include <src/layout/IHyprLayout.hpp>

struct Window {
    PHLWINDOW handle;
    CBox      location;
};

typedef std::vector<Window> Windows;

class Layout;
class Workspace {
  public:
    Workspace(Layout* layout, PHLWORKSPACE workspace, PHLMONITOR monitor) : layout(layout), workspace(workspace), monitor(monitor) {};
    void            add(PHLWINDOW);
    void            remove(PHLWINDOW);

    void            update();
    void            updateAccordion();

    CBox            applyConstraints(const CBox& box) const;
    CBox const      getSize();

    PHLWORKSPACEREF workspace;
    PHLMONITORREF   monitor;
    Windows         windows;
    int             index = 0;
    Layout*         layout;
};

typedef std::vector<Workspace> Workspaces;

class Layout : public IHyprLayout {
  public:
    Layout() {};

    /* IHyprLayout garbage */
    virtual void                     onWindowCreatedTiling(PHLWINDOW, eDirection direction = DIRECTION_DEFAULT);
    virtual void                     onWindowRemovedTiling(PHLWINDOW);
    virtual bool                     isWindowTiled(PHLWINDOW);
    virtual void                     recalculateMonitor(const MONITORID&);
    virtual void                     recalculateWindow(PHLWINDOW);
    virtual void                     onBeginDragWindow();
    virtual void                     resizeActiveWindow(const Vector2D&, eRectCorner corner = CORNER_NONE, PHLWINDOW pWindow = nullptr);
    virtual void                     fullscreenRequestForWindow(PHLWINDOW pWindow, const eFullscreenMode CURRENT_EFFECTIVE_MODE, const eFullscreenMode EFFECTIVE_MODE);
    virtual std::any                 layoutMessage(SLayoutMessageHeader, std::string);
    virtual SWindowRenderLayoutHints requestRenderHints(PHLWINDOW);
    virtual void                     switchWindows(PHLWINDOW, PHLWINDOW);
    virtual void                     moveWindowTo(PHLWINDOW, const std::string& dir, bool silent);
    virtual void                     alterSplitRatio(PHLWINDOW, float, bool);
    virtual std::string              getLayoutName();
    virtual void                     replaceWindowDataWith(PHLWINDOW from, PHLWINDOW to);
    virtual Vector2D                 predictSizeForNewWindowTiled();

    virtual void                     onEnable();
    virtual void                     onDisable();
    virtual void                     onWindowFocusChange(PHLWINDOW w);

    PHLWINDOW                        focusedWindow = nullptr;

  private:
    Workspaces workspaces;
};
