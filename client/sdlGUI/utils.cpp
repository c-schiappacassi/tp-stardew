#include "utils.h"

#include <tuple>

bool operator<(const ClipId& a, const ClipId& b) {
    return std::tie(a.sprite_id, a.action, a.direction, a.item_id) <
           std::tie(b.sprite_id, b.action, b.direction, b.item_id);
}

bool operator==(const ClipId& a, const ClipId& b) {
    return a.sprite_id == b.sprite_id && a.action == b.action &&
           a.direction == b.direction && a.item_id == b.item_id;
}
