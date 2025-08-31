#include "Layout.hpp"

#define PADDING 20

void Node::recalc(const CBox& rect) {
    if (isSplit()) {
        int  splitSize = splitDir == SplitDir::HORIZONTAL ? rect.w / 2 : rect.h / 2;
        CBox b1;
        CBox b2;
        if (splitDir == SplitDir::HORIZONTAL) {
            b1.w = splitSize;
            b2.x += splitSize;
            b2.w -= splitSize;
        } else {
            b1.h = splitSize;
            b2.y += splitSize;
            b2.h -= splitSize;
        }
        if (first) {
            first->recalc(b1);
        }
        if (second) {
            second->recalc(b2);
        }
    } else if (isAccordion()) {
        size_t n = windows.size();
        if (n == 0)
            return;
        const int padding = PADDING;
        int       offset  = rect.y;
        for (size_t i = 0; i < n; i++) {
            CBox b = rect;
            b.y    = offset;
            if (i == index) {
                b.h = padding * (i * n - 1);
            } else {
                b.h = padding;
            }
            if (windows[i].window) {
                windows[i].wRect = b;
            }
            offset += b.h;
        }
    } else {
        if (window.window) {
            window.wRect = rect;
        }
    }
}
