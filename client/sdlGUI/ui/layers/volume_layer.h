#pragma once

#include <cstddef>

#include "modal_layer.h"

class Audio;

class VolumeLayer : public ModalLayer {
private:
    Audio& audio;
    std::size_t selected = 0;
    bool preview_pending = false;

    int level_of(std::size_t row) const;
    void adjust(std::size_t row, int delta);

protected:
    Focus on_key(Key key, Out& out) override;
    Focus on_button(std::size_t index, Out& out) override;

public:
    explicit VolumeLayer(Audio& audio_);

    bool visible() const override;
    void on_focus() override;
    void draw(const RenderInfo& ctx) override;
};
