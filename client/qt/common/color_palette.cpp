#include "color_palette.h"

#include <QList>

#include "qt/qt_constants.h"

namespace {
const QList<QColor> colorStops = {QColor(0, 0, 0),      QColor(60, 35, 15),    QColor(110, 70, 30),
                                  QColor(170, 120, 60), QColor(230, 200, 120), QColor(230, 120, 30),
                                  QColor(200, 30, 30),  QColor(230, 100, 160), QColor(130, 50, 170),
                                  QColor(40, 80, 210),  QColor(40, 190, 210),  QColor(50, 170, 60),
                                  QColor(255, 255, 255)};
}

QColor colorAt(int value) {
    const double position = static_cast<double>(value) / SLIDER_MAX * (colorStops.size() - 1);
    const int i = qMin(static_cast<int>(position), static_cast<int>(colorStops.size()) - 2);
    const double t = position - i;
    const QColor& a = colorStops[i];
    const QColor& b = colorStops[i + 1];
    return QColor(a.red() + (b.red() - a.red()) * t, a.green() + (b.green() - a.green()) * t,
                  a.blue() + (b.blue() - a.blue()) * t);
}

QString sliderStyle() {
    QString stops;
    for (int i = 0; i < colorStops.size(); ++i) {
        stops += QString("stop:%1 %2, ")
                         .arg(static_cast<double>(i) / (colorStops.size() - 1))
                         .arg(colorStops[i].name());
    }
    stops.chop(2);
    return QString("QSlider::groove:horizontal { height: 6px; border: 3px solid #64320a;"
                   " background: qlineargradient(x1:0, y1:0, x2:1, y2:0, %1); }"
                   "QSlider::handle:horizontal { width: 16px; margin: -8px 0; background: #ffe6aa;"
                   " border: 3px solid #64320a; }")
            .arg(stops);
}

Color toColor(const QColor& color) {
    return Color{static_cast<uint8_t>(color.red()), static_cast<uint8_t>(color.green()),
                 static_cast<uint8_t>(color.blue())};
}
