#include "hit_flash.h"

HitFlash::HitFlash(TintEmitter& vfx): vfx(vfx) {}

void HitFlash::on_damage(const HealthChange&) { vfx.flash(); }
