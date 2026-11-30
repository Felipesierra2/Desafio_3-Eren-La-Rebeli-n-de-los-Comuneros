#include "PlataformaMovil.h"
#include <qbrush.h>
#include <QtMath>
#include <QPen>
#include <QPixmap>
#include <QGraphicsPixmapItem>
#include <QDebug>



PlataformaMovil::PlataformaMovil(qreal x, qreal y,
                                 qreal ancho, qreal alto,
                                 qreal amplitud, qreal periodo,
                                 bool usarTextura)
    : QGraphicsRectItem(0, 0, ancho, alto),
    posicionEquilibrioY(y),
    amplitud(amplitud),
    frecuenciaAngular(2.0 * M_PI / periodo),
    tiempo(0),
    desplazamientoY(0)
{
    setPos(x, y);
    setBrush(QColor(180, 130, 70));
    setPen(Qt::NoPen);

    if (!usarTextura)
    {
        if (!obtenerSpritesCenitales().isNull())
        {
            imagenSoldado = new QGraphicsPixmapItem(this);

            setBrush(QBrush(Qt::NoBrush));

            actualizarSprite();
        }
        else
        {
            setBrush(QColor(190, 65, 55));

            qWarning() << "No se pudieron cargar "
                          "los sprites cenitales";
        }

        return;
    }

    const QPixmap textura(
        ":/escenarios/Momento_ll/escenarios/plataforma.png"
        );

    if (!textura.isNull())
    {
        QGraphicsPixmapItem* imagen =
            new QGraphicsPixmapItem(
                textura.scaled(
                    qRound(ancho),
                    qRound(alto),
                    Qt::IgnoreAspectRatio,
                    Qt::FastTransformation
                    ),
                this
                );

        imagen->setPos(0, 0);
        setBrush(QBrush(Qt::NoBrush));
    }
    else
    {
        qWarning() << "No se pudo cargar la textura de la plataforma";
    }
}

void PlataformaMovil::actualizar(qreal deltaTiempo)
{
    qreal posicionAnteriorY = pos().y();

    tiempo += deltaTiempo;

    qreal nuevaY = posicionEquilibrioY
                   + amplitud * qSin(frecuenciaAngular * tiempo);

    desplazamientoY = nuevaY - posicionAnteriorY;

    setY(nuevaY);

    if (imagenSoldado)
        actualizarAnimacion(deltaTiempo);
}

qreal PlataformaMovil::obtenerDesplazamientoY() const
{
    return desplazamientoY;
}

const QPixmap& PlataformaMovil::obtenerSpritesCenitales()
{
    static const QPixmap sprites(
        ":/sprites/Momento_ll/sprites/SoldadoCenital.png"
        );

    return sprites;
}

void PlataformaMovil::actualizarSprite()
{
    if (!imagenSoldado)
        return;

    const QPixmap& sprites = obtenerSpritesCenitales();

    QPixmap fotograma = sprites.copy(
        fotogramaActual * TAM_FOTOGRAMA,
        filaActual * TAM_FOTOGRAMA,
        TAM_FOTOGRAMA,
        TAM_FOTOGRAMA
        );

    const int lado = 45;

    fotograma = fotograma.scaled(
        lado, lado,
        Qt::KeepAspectRatio,
        Qt::FastTransformation
        );

    imagenSoldado->setPixmap(fotograma);

    imagenSoldado->setPos(
        (rect().width() - lado) / 2.0,
        (rect().height() - lado) / 2.0
        );
}

void PlataformaMovil::actualizarAnimacion(qreal deltaTiempo)
{
    if (!imagenSoldado)
        return;

    bool cambioSprite = false;

    int nuevaFila = filaActual;

    if (desplazamientoY < 0)
        nuevaFila = 0;
    else if (desplazamientoY > 0)
        nuevaFila = 1;

    if (nuevaFila != filaActual)
    {
        filaActual = nuevaFila;
        cambioSprite = true;
    }

    tiempoAnimacion += deltaTiempo;

    if (tiempoAnimacion >= DURACION_FOTOGRAMA)
    {
        tiempoAnimacion -= DURACION_FOTOGRAMA;

        fotogramaActual =
            (fotogramaActual + 1) % TOTAL_FOTOGRAMAS;

        cambioSprite = true;
    }

    if (cambioSprite)
        actualizarSprite();
}
