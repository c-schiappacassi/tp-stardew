#pragma once

#include <QColor>
#include <QString>

#include "dtos/player_dtos.h"

QColor colorAt(int value);
QString sliderStyle();
Color toColor(const QColor& color);
