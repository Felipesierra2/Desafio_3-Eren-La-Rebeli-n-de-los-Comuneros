#include "PersonajeNoJugable.h"
#include <QPainter>
#include <QPen>
#include <QDebug>

PersonajeNoJugable::PersonajeNoJugable()
    : QGraphicsRectItem(0, 0, 35, 45)
{
    setBrush(Qt::darkGreen);
    setPen(Qt::NoPen);

    sprite.load(
        ":/sprites/Momento_ll/sprites/Galan.png"
        );

    if (sprite.isNull())
        qWarning() << "No se pudo cargar el sprite de Galan";
}

void PersonajeNoJugable::paint(
    QPainter* painter,
    const QStyleOptionGraphicsItem* option,
    QWidget* widget)
{
    if (sprite.isNull())
    {
        QGraphicsRectItem::paint(painter, option, widget);
        return;
    }

    painter->save();

    painter->setRenderHint(
        QPainter::SmoothPixmapTransform, false
        );

    QSizeF dimensiones = sprite.size();

    dimensiones.scale(
        rect().size() * 2.0,
        Qt::KeepAspectRatio
        );

    QRectF destino(
        rect().center().x() - dimensiones.width() / 2.0,
        rect().bottom() - dimensiones.height(),
        dimensiones.width(),
        dimensiones.height()
        );

    painter->translate(2 * rect().center().x(), 0);
    painter->scale(-1, 1);

    painter->drawPixmap(
        destino,
        sprite,
        QRectF(sprite.rect())
        );

    painter->restore();
}

QRectF PersonajeNoJugable::boundingRect() const
{
    return QRectF(
        -rect().width() / 2.0,
        -rect().height(),
        rect().width() * 2.0,
        rect().height() * 2.0
        );
}
