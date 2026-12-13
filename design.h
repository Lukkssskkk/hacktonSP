#pragma once
#include <QColor>
#include <QtGlobal>
#include <QPixmap>
#include <QPainter>
#include <QBrush>
#include <QString>

namespace Design {
inline QColor background(){return QColor("#202833");}
inline QColor text(){return QColor("#17202A");}
inline QColor selected(){return QColor("#FFFFFF");}
inline QColor line(){return QColor("#AAAAAA");}
inline QColor energy(){return QColor("#E6B84A");}
inline QColor energyConsumer(){return QColor("#FFDE21");}
inline QColor water(){return QColor("#4BA7D8");}
inline QColor waterConsumer(){return QColor("#77C6D9");}
inline QColor worms(){return QColor("#ED9A8A");}
inline QColor mealworms(){return QColor("#B69A63");}
inline QColor fish(){return QColor("#5C9EAA");}
inline QColor fungi(){return QColor("#A58BC4");}
inline QColor plants(){return QColor("#78A96B");}
inline QColor backgroundColor()
{
    return background();
}

inline QString backgroundImage()
{
    return ":/assets/background.png";
}

constexpr double backgroundOpacity = 0.25;

inline QBrush backgroundBrush()
{
    QPixmap image(backgroundImage());

    if (image.isNull())
        return QBrush(backgroundColor());

    QPixmap result(image.size());
    result.fill(backgroundColor());

    QPainter painter(&result);
    painter.setOpacity(backgroundOpacity);
    painter.drawPixmap(0, 0, image);
    painter.end();

    return QBrush(result);
}
constexpr qreal width=280, height=220, radius=10, padding=12;
constexpr int border=2, selectedBorder=3, darkening=150, titleFont=11, bodyFont=9, lineWidth=2, arrowSize=12;
constexpr int nodeZ=1, connectionZ=0, sceneSize=4000, spacing=35;
}
