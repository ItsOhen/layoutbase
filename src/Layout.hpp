#include <hyprutils/math/Box.hpp>
#include <src/layout/IHyprLayout.hpp>

struct Window {
    PHLWINDOW window;
    CBox      wRect;
};

class Node {
  public:
    enum Type {
        SPLIT,
        LEAF
    };
    enum LeafType {
        WINDOW,
        ACCORDION
    };
    enum SplitDir {
        HORIZONTAL,
        VERTICAL
    };

    Node();

    bool isSplit() const {
        return type == Type::SPLIT;
    };
    bool isLeaf() const {
        return type == Type::LEAF;
    };
    bool isWindow() const {
        return leafType == LeafType::WINDOW;
    };
    bool isAccordion() const {
        return leafType == LeafType::ACCORDION;
    };
    Window getWindow() const {
        return window;
    };
    const std::vector<Window>& getWindows() const {
        return windows;
    };
    uint getIndex() const {
        return index;
    };
    void setIndex(uint i) {
        index = i;
    };
    Node* getFirst() const {
        return first.get();
    };
    Node* getSecond() const {
        return second.get();
    };

    void recalc(const CBox& rect);

  private:
    Type                type;
    LeafType            leafType;
    SplitDir            splitDir;

    SP<Node>            first;
    SP<Node>            second;
    Window              window;
    std::vector<Window> windows;
    uint                index;
};

class Workspace {};

class Layout : public IHyprLayout {
  public:
  private:
    std::vector<Workspace> workspaces;
};
