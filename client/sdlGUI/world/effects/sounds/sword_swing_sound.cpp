#include "sword_swing_sound.h"

SwordSwingSound::SwordSwingSound(SoundEmitter& sfx): sfx(sfx) {}

void SwordSwingSound::on_tool_use(const ToolUse& use) {
    if (use.tool == ItemId::Sword)
        sfx.cue(SoundId::SwordSwing, use.pos);
}
