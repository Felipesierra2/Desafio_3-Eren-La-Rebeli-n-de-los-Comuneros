#ifndef PERSONAJENOJUGABLE_H
#define PERSONAJENOJUGABLE_H

#include <QGraphicsRectItem>
#include <QPixmap>

class PersonajeNoJugable : public QGraphicsRectItem
{
public:
    PersonajeNoJugable();

private:
    QPixmap sprite;
    QRectF boundingRect() const override;

    void paint(QPainter* painter,
               const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
};

#endif
