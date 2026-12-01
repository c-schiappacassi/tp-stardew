#include "modal_layer.h"

Focus ModalLayer::on_key(Key, Out&) { return Focus::Keep; }

Focus ModalLayer::handle(const InputEvent& e, Out& out) {
    if (e.type == InputEvent::Type::KeyDown) {
        return e.repeat ? Focus::Keep : on_key(e.key, out);
    }
    if (e.type == InputEvent::Type::MouseDown && e.button == MouseButton::Left) {
        if (const auto i = hits.hit(e.x, e.y))
            return on_button(*i, out);
    }
    return Focus::Keep;
}
