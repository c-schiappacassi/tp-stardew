#ifndef COLOR_PALETTE_H
#define COLOR_PALETTE_H

#include <QColor>
#include <QString>

#include "dtos/player_dtos.h"

QColor colorAt(int value);
QString sliderStyle();
Color toColor(const QColor& color);

#endif  // COLOR_PALETTE_H
