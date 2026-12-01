#include "rising_edge.h"

bool RisingEdge::update(bool now) {
    const bool fired = last.has_value() && !*last && now;
    last = now;
    return fired;
}
