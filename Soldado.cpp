#include "Soldado.h"
#include "Proyectil.h"
#include <QBrush>
#include <QDebug>
#include <qpainter.h>
#include <QPainterPath>


Soldado::Soldado(TipoSoldado tipoSoldado, Dificultad dificultad)
    : EntidadJuego(
          tipoSoldado == TipoSoldado::COMANDANTE
              ? QRectF(0, 0, ANCHO_COMANDANTE, ALTO_COMANDANTE)
              : QRectF(0, 0, 35, 45),

          tipoSoldado == TipoSoldado::COMANDANTE
              ? VIDA_COMANDANTE
              : VIDA_INICIAL),
    tipo(tipoSoldado),
    dificultad(dificultad)
{
    setBrush(Qt::red);

    switch (tipo)
    {
    case TipoSoldado::DISTANCIA:

        rangoDeteccion = 250;
        rangoAtaque = 180;
        tiempoEntreAtaques = 2.5;

        hojaSprites.load(
            ":/sprites/Momento_ll/sprites/SoldadoDistancia.png");

        break;

    case TipoSoldado::CUERPO_A_CUERPO:

        rangoDeteccion = 150;
        rangoAtaque = 45;
        tiempoEntreAtaques = 1.2;

        hojaSprites.load(
            ":/sprites/Momento_ll/sprites/Soldado.png");

        break;

    case TipoSoldado::COMANDANTE:

        rangoDeteccion = 300;
        rangoAtaque = 55;
        alcanceGolpe = 80;

        tiempoEntreAtaques = 0.8;

        danoAtaque = 2;
        velocidadPersecucion = 130;
        factorRetroceso = 0.35;

        hojaSprites.load(
            ":/sprites/Momento_ll/sprites/Comandante.png");

        fondoVida->setPos(0, -15);
        barraVida->setPos(0, -15);

        break;
    }

    switch (dificultad)
    {
    case Dificultad::FACIL:

        rangoDeteccion *= 0.8;
        tiempoEntreAtaques *= 1.5;

        break;

    case Dificultad::NORMAL:
        break;

    case Dificultad::DIFICIL:

        rangoDeteccion *= 1.2;
        tiempoEntreAtaques *= 0.8;

        if (tipo == TipoSoldado::DISTANCIA)
            distanciaMinima = 110;

        break;
    }

    if (hojaSprites.isNull())
        qDebug() << "Error al cargar los sprites del soldado";
}

Soldado::~Soldado()
{
    delete proyectilPendiente;
}

void Soldado::detectarJugador(const Jugador* jugador)
{
    if (!jugador || estaDerrotado()) {
        jugadorDetectado = false;
        return;
    }

    const qreal distancia =
        calcularDistanciaJugador(jugador);

    jugadorDetectado = distancia <= rangoDeteccion;
}

void Soldado::actualizarEstado(qreal deltaTiempo, Jugador *jugador)
{
    if (!jugador || estaDerrotado())
        return;

    qreal nuevaDireccion = obtenerDireccionJugador(jugador);

    if (estado == EstadoSoldado::RETROCEDIENDO)
        nuevaDireccion *= -1;

    if (nuevaDireccion != 0 && nuevaDireccion != direccionVisual){
        direccionVisual = nuevaDireccion;
        update();
    }

    detectarJugador(jugador);

    if (estado == EstadoSoldado::VIGILANDO){
        if(jugadorDetectado)
            estado = EstadoSoldado::ALERTA;

        return;
    }

    if (estado == EstadoSoldado::ALERTA) {
        if(!jugadorDetectado){
            estado = EstadoSoldado::VIGILANDO;

            return;
        }

        const qreal distancia =
            calcularDistanciaJugador(jugador);

        if (tipo == TipoSoldado::DISTANCIA &&
            dificultad != Dificultad::FACIL &&
            distancia < distanciaMinima)
        {
            estado = EstadoSoldado::RETROCEDIENDO;
            return;
        }

        if (distancia <= rangoAtaque) {
            tiempoEstado = duracionAtaque;
            estado = EstadoSoldado::ATACANDO;
            return;
        }
        else {
            estado = EstadoSoldado::PERSIGUIENDO;
        }

        return;
    }

    if (estado == EstadoSoldado::ATACANDO) {
        tiempoEstado -= deltaTiempo;

        if (tiempoEstado <= 0) {

            if (tipo == TipoSoldado::CUERPO_A_CUERPO ||
                tipo == TipoSoldado::COMANDANTE)
            {
                atacarCuerpoACuerpo(jugador);
            }

            else if (tipo == TipoSoldado::DISTANCIA) {
                if (!proyectilPendiente)
                    proyectilPendiente = atacarDistancia();
            }

            tiempoAtaque = tiempoEntreAtaques;
            estado = EstadoSoldado::RECUPERANDO;
        }

        return;
    }

    if (estado == EstadoSoldado::RETROCEDIENDO)
    {
        const qreal distancia =
            calcularDistanciaJugador(jugador);

        if (distancia >= 130)
        {
            estado = EstadoSoldado::ALERTA;
        }

        return;
    }

    if (estado == EstadoSoldado::PERSIGUIENDO) {
        if (!jugadorDetectado) {
            estado = EstadoSoldado::VIGILANDO;
            return;
        }

        const qreal distancia =
            calcularDistanciaJugador(jugador);

        if (distancia <= rangoAtaque) {
            qDebug() << "Soldado entra en rango de ataque";

            tiempoEstado = duracionAtaque;
            estado = EstadoSoldado::ATACANDO;
        }

        return;
    }

    if (estado == EstadoSoldado::RECUPERANDO) {
        tiempoAtaque -= deltaTiempo;

        if (tiempoAtaque <= 0){
            if(jugadorDetectado)
                estado = EstadoSoldado::ALERTA;
            else
                estado = EstadoSoldado::VIGILANDO;
        }
    }

}

void Soldado::actualizarAnimacion(qreal deltaTiempo)
{
    if (recibiendoDano) {
        tiempoReaccionDano -= deltaTiempo;

        if (tiempoReaccionDano <= 0) {
            tiempoReaccionDano = 0;
            recibiendoDano = false;
        }
    }

    int nuevaFila = 0;

    if (estado == EstadoSoldado::ATACANDO)
        nuevaFila = 2;

    else if (desplazamientoActivo)
        nuevaFila = 1;

    if (recibiendoDano)
        nuevaFila = 3;

    if (nuevaFila != filaAnimacion) {
        filaAnimacion = nuevaFila;
        fotogramaActual = 0;
        tiempoAnimacion = 0;
    }

    qreal duracionActual = duracionFotograma;

    bool animacionAtaque =
        estado == EstadoSoldado::ATACANDO && !recibiendoDano;

    if (animacionAtaque)
        duracionActual = duracionFotogramaAtaque;

    tiempoAnimacion += deltaTiempo;

    if (tiempoAnimacion >= duracionActual) {
        tiempoAnimacion -= duracionActual;

        if (animacionAtaque) {
            if (fotogramaActual < 3)
                fotogramaActual++;
        }
        else {
            fotogramaActual = (fotogramaActual + 1) % 4;
        }
    }

    update();
}

EstadoSoldado Soldado::obtenerEstado() const
{
    return estado;
}

TipoSoldado Soldado::obtenerTipo() const
{
    return tipo;
}

void Soldado::recibirDano(int cantidad, qreal impulsoX)
{

    if (cantidad <= 0 || estaDerrotado())
        return;

    EntidadJuego::recibirDano(
        cantidad,
        impulsoX * factorRetroceso
        );

    if (estaDerrotado())
        return;

    recibiendoDano = true;
    tiempoReaccionDano = 0.25;
}

void Soldado::atacarCuerpoACuerpo(Jugador* jugador)
{
    if (!jugador)
        return;

    const QRectF limitesSoldado = obtenerCuerpoFisico();
    const QRectF limitesEren = jugador->obtenerCuerpoFisico();

    const qreal distanciaX = qAbs(
        limitesSoldado.center().x() -
        limitesEren.center().x()
        );

    const bool estaAlAlcance =
        distanciaX <= alcanceGolpe &&
        limitesSoldado.top() < limitesEren.bottom() &&
        limitesSoldado.bottom() > limitesEren.top();

    if (estaAlAlcance)
    {
        const qreal direccionRetroceso =
            limitesEren.center().x() >
                    limitesSoldado.center().x() ? 1 : -1;

        jugador->recibirDano(danoAtaque, direccionRetroceso);
    }
}

Proyectil* Soldado::atacarDistancia()
{
    if (tipo != TipoSoldado::DISTANCIA || estaDerrotado())
        return nullptr;

    Proyectil* proyectil = new Proyectil(direccionVisual);

    const QRectF limitesSoldado = obtenerCuerpoFisico();

    qreal posicionX;

    if (direccionVisual > 0)
        posicionX = limitesSoldado.right();
    else
        posicionX = limitesSoldado.left() - proyectil->rect().width();

    qreal posicionY = limitesSoldado.center().y();

    proyectil->setPos(posicionX, posicionY);

    return proyectil;
}

Proyectil* Soldado::recogerProyectil()
{
    Proyectil* proyectil = proyectilPendiente;

    proyectilPendiente = nullptr;

    return proyectil;
}

qreal Soldado::obtenerDireccionJugador(
    const Jugador* jugador) const
{
    if (!jugador)
        return 0;

    const qreal diferencia =
        jugador->obtenerCuerpoFisico().center().x() -
        obtenerCuerpoFisico().center().x();

    if (diferencia > 0)
        return 1;

    if (diferencia < 0)
        return -1;

    return 0;
}

void Soldado::actualizarPersecucion(qreal deltaTiempo,
                                    const Jugador* jugador)
{
    desplazamientoActivo = false;

    if (!jugador || estaDerrotado() || estaEnRetroceso()
        || deltaTiempo <= 0)
        return;

    const qreal velocidadRetirada = 180;

    const qreal direccion = obtenerDireccionJugador(jugador);

    const bool retiradaDuranteRecuperacion =
        dificultad == Dificultad::DIFICIL &&
        tipo == TipoSoldado::DISTANCIA &&
        estado == EstadoSoldado::RECUPERANDO &&
        jugadorDetectado &&
        calcularDistanciaJugador(jugador) < distanciaMinima;

    if (estado == EstadoSoldado::RETROCEDIENDO ||
        retiradaDuranteRecuperacion)
    {
        const qreal desplazamientoX =
            -direccion * velocidadRetirada * deltaTiempo;

        desplazamientoActivo =
            moverHorizontalSeguro(desplazamientoX);

        if (desplazamientoActivo)
        {
            direccionVisual = -direccion;
        }
        else
        {
            if (direccion != 0)
                direccionVisual = direccion;

            if (estado == EstadoSoldado::RETROCEDIENDO)
            {
                const qreal distancia =
                    calcularDistanciaJugador(jugador);

                if (jugadorDetectado && distancia <= rangoAtaque)
                {
                    tiempoEstado = duracionAtaque;
                    estado = EstadoSoldado::ATACANDO;
                }
                else
                {
                    estado = EstadoSoldado::VIGILANDO;
                }
            }
        }

        update();
        return;
    }

    const bool persecucionDuranteRecuperacion =
        (tipo == TipoSoldado::COMANDANTE ||
         (dificultad == Dificultad::DIFICIL &&
          tipo == TipoSoldado::CUERPO_A_CUERPO)) &&
        estado == EstadoSoldado::RECUPERANDO &&
        jugadorDetectado;

    if (estado != EstadoSoldado::PERSIGUIENDO &&
        !persecucionDuranteRecuperacion)
    {
        return;
    }

    if (persecucionDuranteRecuperacion &&
        calcularDistanciaJugador(jugador) <= rangoAtaque)
    {
        return;
    }

    const qreal desplazamientoX =
        direccion * velocidadPersecucion * deltaTiempo;

    desplazamientoActivo =
        moverHorizontalSeguro(desplazamientoX);
}

void Soldado::paint(QPainter *painter,
                    const QStyleOptionGraphicsItem *option,
                    QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    if (hojaSprites.isNull())
        return;

    QRectF origen(
        fotogramaActual * 256,
        filaAnimacion * 256,
        256,
        256
        );

    const QRectF destino =
        tipo == TipoSoldado::COMANDANTE
            ? QRectF(-15, -15, 80, 80)
            : QRectF(-10, -10, 100, 65);

    painter->save();

    if(direccionVisual < 0){
        qreal centroX = rect().center().x();

        painter->translate(2 * centroX, 0);
        painter->scale(-1,1);
    }

    painter->drawPixmap(destino, hojaSprites, origen);

    painter->restore();
}

QRectF Soldado::boundingRect() const
{
    if (tipo == TipoSoldado::COMANDANTE)
        return QRectF(-15, -15, 80, 80);

    return QRectF(-65, -10, 165, 65);
}

QPainterPath Soldado::shape() const
{
    QPainterPath camino;
    camino.addRect(rect());

    return camino;
}

qreal Soldado::calcularDistanciaJugador(
    const Jugador* jugador) const
{
    return qAbs(
        obtenerCuerpoFisico().center().x() -
        jugador->obtenerCuerpoFisico().center().x()
        );
}
