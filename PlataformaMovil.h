#ifndef PLATAFORMAMOVIL_H
#define PLATAFORMAMOVIL_H

#include <qgraphicsitem.h>
#include <QPixmap>

class QGraphicsPixmapItem;

class PlataformaMovil: public QGraphicsRectItem
{
private:
    qreal posicionEquilibrioY;
    qreal amplitud;
    qreal frecuenciaAngular;
    qreal tiempo;
    qreal desplazamientoY;

    static constexpr int TAM_FOTOGRAMA = 256;
    static constexpr int TOTAL_FOTOGRAMAS = 4;
    static constexpr qreal DURACION_FOTOGRAMA = 0.15;

    static const QPixmap& obtenerSpritesCenitales();

    QGraphicsPixmapItem* imagenSoldado = nullptr;

    int fotogramaActual = 0;
    int filaActual = 1;

    qreal tiempoAnimacion = 0;

    void actualizarAnimacion(qreal deltaTiempo);
    void actualizarSprite();
public:
    PlataformaMovil(qreal x, qreal y,
                    qreal ancho, qreal alto,
                    qreal amplitud, qreal periodo,
                    bool usarTextura = true);

    void actualizar(qreal deltaTiempo);

    qreal obtenerDesplazamientoY() const;

};

#endif // PLATAFORMAMOVIL_H
