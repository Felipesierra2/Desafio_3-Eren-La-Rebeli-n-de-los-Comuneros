#include "Juego.h"
#include "Jugador.h"
#include "Proyectil.h"
#include "Soldado.h"
#include "PersonajeNoJugable.h"

#include <QGraphicsScene>
#include <QKeyEvent>
#include <QTimer>
#include <QtMath>
#include <QSizePolicy>
#include <QDebug>
#include <QMessageBox>
#include <QPushButton>
#include <QPainter>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QFont>

Juego::Juego(Dificultad dificultad, QWidget *parent)
    : QGraphicsView(parent),
    dificultadActual(dificultad),
    escena(new QGraphicsScene(this)),
    temporizador(new QTimer(this))
{
    setWindowTitle("Rebelion de los Comuneros");

    setSizePolicy(QSizePolicy::Expanding,
                  QSizePolicy::Expanding);

    setScene(escena);
    scale(2.0, 2.0);

    setRenderHint(QPainter::Antialiasing);
    setBackgroundBrush(QBrush(QColor(28, 32, 45)));

    fondoNivel1.load(
        ":/escenarios/Momento_ll/escenarios/fondoNivel1.png"
        );

    texturaCaja.load(
        ":/escenarios/Momento_ll/escenarios/Caja.png"
        );

    texturaMuro.load(
        ":/escenarios/Momento_ll/escenarios/muro.png"
        );

    fondoNivel2.load(
        ":/escenarios/Momento_ll/escenarios/FondoNivel2.png"
        );

    if (texturaMuro.isNull())
        qWarning() << "No se pudo cargar la textura del muro";

    if (fondoNivel1.isNull())
    {
        throw std::runtime_error(
            "No se pudo cargar el fondo del nivel 1"
            );
    }

    if (texturaCaja.isNull())
        qWarning() << "No se pudo cargar la textura de la caja";

    if (fondoNivel2.isNull())
    {
        qWarning() << "No se pudo cargar el fondo del nivel 2";
    }
    else
    {
        fondoNivel2 = fondoNivel2.scaled(
            ANCHO_VISTA,
            ALTO_VISTA,
            Qt::KeepAspectRatioByExpanding,
            Qt::FastTransformation
            );
    }

    texturaBarricada.load(
        ":/escenarios/Momento_ll/escenarios/BarricadaNivel2.png"
        );

    texturaMetaNivel2.load(
        ":/escenarios/Momento_ll/escenarios/EntradaZipaquira.png"
        );

    if (texturaBarricada.isNull())
    {
        qWarning() << "No se pudo cargar la barricada";
    }
    else
    {
        texturaBarricada = texturaBarricada.scaledToHeight(
            35, Qt::FastTransformation
            );
    }

    if (texturaMetaNivel2.isNull())
    {
        qWarning() << "No se pudo cargar la entrada a Zipaquira";
    }
    else
    {
        texturaMetaNivel2 = texturaMetaNivel2.scaled(
            120, 40,
            Qt::KeepAspectRatio,
            Qt::FastTransformation
            );
    }

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    cargarSpritesCenitales();
    construirNivelActual();
    actualizarCamara();

    reproducirMusicaNivel();

    setFocusPolicy(Qt::StrongFocus);
    setFocus();

    connect(temporizador, &QTimer::timeout,
            this, &Juego::actualizarJuego);

    reloj.start();

    if (nivelActual == 2)
        relojNivel2.start();

    temporizador->start(16);
}

void Juego::keyPressEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) {
        event->accept();
        return;
    }

    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        izquierdaPresionada = true;
        break;

    case Qt::Key_Right:
    case Qt::Key_D:
        derechaPresionada = true;
        break;

    case Qt::Key_Up:
    case Qt::Key_W:
        if (nivelActual == 1)
            jugador->saltar();
        else
            arribaPresionada = true;

        break;

    case Qt::Key_Down:
    case Qt::Key_S:
        if (nivelActual == 2)
            abajoPresionada = true;

        break;

    case Qt::Key_Space:
        if (nivelActual != 1)
            break;

        if (partidaTerminada ||
            nivelCompletado ||
            jugador->estaDerrotado())
        {
            event->accept();
            return;
        }

        if (jugador->atacar())
            gestorAudio.reproducirEfecto(EfectoSonido::ATAQUE);

        break;

    case Qt::Key_E:
        if (nivelActual == 1)
            interactuarConGalan();

        break;

    default:
        QGraphicsView::keyPressEvent(event);
        return;
    }

    event->accept();
}

void Juego::keyReleaseEvent(QKeyEvent *event)
{
    if (event->isAutoRepeat()) {
        event->accept();
        return;
    }

    switch (event->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        izquierdaPresionada = false;
        break;

    case Qt::Key_Right:
    case Qt::Key_D:
        derechaPresionada = false;
        break;
    case Qt::Key_Up:
    case Qt::Key_W:
        arribaPresionada = false;
        break;

    case Qt::Key_Down:
    case Qt::Key_S:
        abajoPresionada = false;
        break;

    default:
        QGraphicsView::keyReleaseEvent(event);
        return;
    }

    event->accept();
}

void Juego::actualizarJuego()
{
    qreal deltaTiempo = reloj.restart() / 1000.0;

    deltaTiempo = qMin(deltaTiempo, 0.05);

    switch (nivelActual)
    {
    case 1:
        actualizarNivel1(deltaTiempo);
        break;

    case 2:
        actualizarNivel2(deltaTiempo);
        break;
    }
}

void Juego::actualizarNivel1(qreal deltaTiempo)
{
    if (plataformaMovil)
        plataformaMovil->actualizar(deltaTiempo);

    const qreal velocidadHorizontal = 180;

    qreal direccionHorizontal = 0;

    if (izquierdaPresionada)
        direccionHorizontal -= 1;

    if (derechaPresionada)
        direccionHorizontal += 1;

    jugador->movimientoHorizontal(direccionHorizontal * velocidadHorizontal * deltaTiempo,
                                  deltaTiempo);

    const bool eraTitan = jugador->esTitan();

    jugador->actualizarMovimiento(deltaTiempo);

    if (!eraTitan && jugador->esTitan())
    {
        gestorAudio.reproducirEfecto(
            EfectoSonido::TRANSFORMACION
            );
    }

    actualizarHorda();

    for (Soldado* soldado : std::as_const(soldados))
    {
        if (soldado->estaDerrotado())
            continue;

        soldado->actualizarEstado(deltaTiempo, jugador);

        Proyectil* nuevoProyectil = soldado->recogerProyectil();

        if (nuevoProyectil) {
            escena->addItem(nuevoProyectil);
            proyectiles.push_back(nuevoProyectil);

            gestorAudio.reproducirEfecto(EfectoSonido::DISPARO);
        }

        soldado->actualizarPersecucion(deltaTiempo, jugador);

        soldado->actualizarAnimacion(deltaTiempo);
    }

    for (auto it = soldados.begin(); it != soldados.end(); ){
        Soldado* soldado = *it;

        if (soldado->estaDerrotado())
        {
            jugador->desaparecerSoldado(soldado);

            scene()->removeItem(soldado);
            delete soldado;

            it = soldados.erase(it);
        }
        else
        {
            soldado->actualizar(deltaTiempo);
            ++it;
        }
    }

    for (auto it = proyectiles.begin(); it != proyectiles.end(); )
    {
        Proyectil* proyectil = *it;

        proyectil->actualizar(deltaTiempo);

        QRectF limitesProyectil = proyectil->sceneBoundingRect();

        bool impactoObstaculo = false;

        for (QGraphicsRectItem* columna : columnas)
        {
            if (columna &&
                limitesProyectil.intersects(columna->sceneBoundingRect()))
            {
                impactoObstaculo = true;
                break;
            }
        }

        if (!impactoObstaculo)
        {
            for (QGraphicsRectItem* plataforma : plataformas)
            {
                if (plataforma &&
                    limitesProyectil.intersects(plataforma->sceneBoundingRect()))
                {
                    impactoObstaculo = true;
                    break;
                }
            }
        }

        if (impactoObstaculo)
        {
            escena->removeItem(proyectil);
            delete proyectil;

            it = proyectiles.erase(it);
            continue;
        }

        QRectF limitesEscena = escena->sceneRect();

        const QRectF limitesEren =
            jugador->obtenerCuerpoFisico();

        if (limitesProyectil.intersects(limitesEren))
        {
            qreal direccionRetroceso =
                proyectil->x() < limitesEren.center().x() ? 1 : -1;

            jugador->recibirDano(1, direccionRetroceso);

            escena->removeItem(proyectil);
            delete proyectil;

            it = proyectiles.erase(it);
            continue;
        }

        if (limitesProyectil.right() < limitesEscena.left() ||
            limitesProyectil.left() > limitesEscena.right())
        {
            escena->removeItem(proyectil);
            delete proyectil;

            it = proyectiles.erase(it);
        }
        else {
            ++it;
        }
    }

    if (jugador->recogerImpacto())
        gestorAudio.reproducirEfecto(EfectoSonido::IMPACTO);

    if (jugador->animacionMuerteFinalizada())
    {
        gestionarDerrota();
        return;
    }

    actualizarCamara();
}

void Juego::construirNivel1()
{
    escena->setSceneRect(
        0, 0, ANCHO_NIVEL1, ALTO_VISTA
        );

    crearPlataforma(
        0, ALTURA_PISO,
        ANCHO_NIVEL1, ALTO_VISTA - ALTURA_PISO
        );

    plataformas.back()->setBrush(QBrush(Qt::NoBrush));

    construirZonaSocorro();
    construirZonaResistencia();
    construirZonaObstaculos();
    construirZonaEncuentro();

    jugador = new Jugador();

    escena->addItem(jugador);
    jugador->setPos(50, ALTURA_PISO - 45);

    jugador->establecerColumnas(columnas);
    jugador->establecerPlataformas(plataformas);
}

void Juego::construirZonaSocorro()
{
    crearColumna(350, ALTURA_PISO - 30, 35, 30);

    crearSoldado(
        TipoSoldado::CUERPO_A_CUERPO,
        260, ALTURA_PISO - 45
        );

    crearSoldado(
        TipoSoldado::DISTANCIA,
        400, ALTURA_PISO - 45
        );
}

void Juego::construirZonaResistencia(){
    crearColumna(1050, ALTURA_PISO - 40, 40, 40);
    crearColumna(1350, ALTURA_PISO - 30, 40, 30);

    crearSoldado(
        TipoSoldado::CUERPO_A_CUERPO,
        950, ALTURA_PISO - 45);

    crearSoldado(
        TipoSoldado::DISTANCIA,
        1240, ALTURA_PISO - 45);

    crearSoldado(
        TipoSoldado::CUERPO_A_CUERPO,
        1500, ALTURA_PISO - 45);
}

void Juego::construirZonaObstaculos(){
    plataformaMovil = new PlataformaMovil(
        1840, 490, 120, 20, 45, 2.0
        );

    escena->addItem(plataformaMovil);
    plataformas.push_back(plataformaMovil);

    crearColumna(2000, ALTURA_PISO - 140, 160, 140);
}

void Juego::construirZonaEncuentro()
{
    galan = new PersonajeNoJugable();

    galan->setPos(
        ANCHO_NIVEL1 - 100,
        ALTURA_PISO - 45
        );

    escena->addItem(galan);
}

void Juego::construirNivel2(){
    escena->setSceneRect(0, 0, ANCHO_VISTA, ALTO_VISTA);

    resetTransform();

    tiempoRestante = DURACION_NIVEL2;

    jugadorCenital = escena->addRect(
        0, 0, 30, 30,
        QPen(Qt::NoPen),
        QBrush(QColor(60, 130, 220))
        );

    jugadorCenital->setPos(
        ANCHO_VISTA / 2.0 - 15,
        ALTO_VISTA - 60
        );

    filaCenital = 0;
    fotogramaCenital = 0;
    tiempoAnimacionCenital = 0;

    if (!fotogramasCenitales[0][0].isNull())
    {
        imagenJugadorCenital = new QGraphicsPixmapItem(
            fotogramasCenitales[0][0], jugadorCenital);
        imagenJugadorCenital->setPos(
            (jugadorCenital->rect().width() - LADO_SPRITE_CENITAL) / 2.0,
            (jugadorCenital->rect().height() - LADO_SPRITE_CENITAL) / 2.0);
        jugadorCenital->setBrush(QBrush(Qt::NoBrush));
    }
    jugadorCenital->setZValue(10);

    metaNivel2 = escena->addRect(
        0, 0, 120, 40,
        QPen(Qt::NoPen),
        QBrush(QColor(60, 180, 90))
        );

    metaNivel2->setPos(
        ANCHO_VISTA / 2.0 - 60,
        20
        );

    if (!texturaMetaNivel2.isNull())
    {
        QGraphicsPixmapItem* imagenMeta = new QGraphicsPixmapItem(
            texturaMetaNivel2, metaNivel2);
        imagenMeta->setPos(
            (metaNivel2->rect().width() - texturaMetaNivel2.width()) / 2.0,
            (metaNivel2->rect().height() - texturaMetaNivel2.height()) / 2.0);
        metaNivel2->setBrush(QBrush(Qt::NoBrush));
    }

    textoTiempo = escena->addText(
        QString("Tiempo: %1 s").arg(qCeil(tiempoRestante))
        );

    textoTiempo->setDefaultTextColor(Qt::white);
    textoTiempo->setFont(QFont("Arial", 16, QFont::Bold));
    textoTiempo->setPos(10, 10);
    textoTiempo->setZValue(100);

    crearColumna(0, 430, 560, 35);

    crearColumna(240, 320, 560, 35);

    crearColumna(0, 210, 560, 35);

    crearColumna(240, 100, 560, 35);

    crearObstaculoMovil(380, 380, 45, 25, 20, 2.0);

    crearObstaculoMovil(300, 270, 45, 25, 20, 2.8);

    crearObstaculoMovil(440, 160, 45, 25, 20, 1.5);

    actualizarCamara();
}

void Juego::actualizarNivel2(qreal deltaTiempo)
{
    tiempoRestante = qMax(
        0.0,
        DURACION_NIVEL2 - relojNivel2.elapsed() / 1000.0
        );

    const int segundos = qCeil(tiempoRestante);

    const QString texto =
        QString("Tiempo: %1 s").arg(segundos);

    if (textoTiempo->toPlainText() != texto)
        textoTiempo->setPlainText(texto);

    if (tiempoRestante <= 10)
        textoTiempo->setDefaultTextColor(Qt::red);

    if (tiempoRestante <= 0)
    {
        gestionarDerrota();
        return;
    }

    const QPointF posicionAnterior = jugadorCenital->pos();
    actualizarMovimientoCenital(deltaTiempo);
    const QPointF desplazamientoReal = jugadorCenital->pos() - posicionAnterior;
    actualizarAnimacionCenital(deltaTiempo, desplazamientoReal.x(), desplazamientoReal.y());
    actualizarObstaculosMoviles(deltaTiempo);

    for (PlataformaMovil* obstaculo : obstaculosMoviles)
    {
        if (jugadorCenital->collidesWithItem(obstaculo))
        {
            gestionarDerrota();
            return;
        }
    }

    if (jugadorCenital->collidesWithItem(metaNivel2))
    {
        completarNivel();
        return;
    }
}

void Juego::actualizarCamara()
{
    if (nivelActual == 2)
    {
        fitInView(escena->sceneRect(),
                  Qt::KeepAspectRatio);
        return;
    }

    if (!jugador)
        return;

    const qreal alturaVisible =
        viewport()->height() / transform().m22();

    centerOn(
        jugador->sceneBoundingRect().center().x(),
        ALTO_VISTA - alturaVisible / 2.0
        );
}

void Juego::crearSoldado(TipoSoldado tipo, qreal x, qreal y)
{
    Soldado* soldado = new Soldado(tipo, dificultadActual);

    soldado->setPos(x, y);
    soldado->establecerColumnasEscenario(columnas);

    escena->addItem(soldado);
    soldados.append(soldado);
}

void Juego::crearPlataforma(qreal x, qreal y,
                            qreal ancho, qreal alto)
{
    plataformas.push_back(
        escena->addRect(
            x, y, ancho, alto,
            QPen(Qt::NoPen),
            QBrush(QColor(180, 130, 80))
            )
        );
}

void Juego::crearColumna(qreal x, qreal y,
                         qreal ancho, qreal alto)
{
    QGraphicsRectItem* columna = escena->addRect(
        x, y, ancho, alto,
        QPen(Qt::NoPen),
        QBrush(QColor(130, 130, 130))
        );

    if (nivelActual == 2)
    {
        if (!texturaBarricada.isNull())
        {
            QPixmap imagenMuro(qRound(ancho), qRound(alto));
            imagenMuro.fill(Qt::transparent);

            QPainter pintor(&imagenMuro);

            pintor.drawTiledPixmap(
                imagenMuro.rect(),
                texturaBarricada
                );

            pintor.end();

            QGraphicsPixmapItem* imagen =
                new QGraphicsPixmapItem(imagenMuro, columna);

            imagen->setPos(x, y);

            columna->setBrush(QBrush(Qt::NoBrush));
        }
        else
        {
            columna->setBrush(QBrush(QColor(110, 90, 65)));
        }

        columnas.push_back(columna);
        return;
    }

    const QPixmap& textura =
        (ancho <= 40 && alto <= 40)
            ? texturaCaja
            : texturaMuro;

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
                columna
                );

        imagen->setPos(x, y);
        columna->setBrush(QBrush(Qt::NoBrush));
    }

    columnas.push_back(columna);
}

bool Juego::jugadorCercaDeGalan() const{
    if (!jugador || !galan)
        return false;

    const QRectF cuerpoJugador = jugador->obtenerCuerpoFisico();
    const QRectF cuerpoGalan = galan->mapRectToScene(galan->rect());

    constexpr qreal RANGO_INTERACCION = 65.0;

    const qreal distanciaX = qAbs(
        cuerpoJugador.center().x() -
        cuerpoGalan.center().x()
        );

    const bool solapamientoVertical =
        cuerpoJugador.bottom() > cuerpoGalan.top() &&
        cuerpoJugador.top() < cuerpoGalan.bottom();

    return distanciaX <= RANGO_INTERACCION &&
           solapamientoVertical;
}


void Juego::interactuarConGalan()
{
    if (nivelCompletado ||
        !jugadorCercaDeGalan() ||
        jugador->obtenerVida() <= 0)
    {
        return;
    }

    if (estadoEmboscada != EstadoEmboscada::SUPERADA)
    {
        qDebug() << "Debes superar la emboscada "
                    "antes de reunirte con Galan";
        return;
    }

    temporizador->stop();

    QMessageBox::information(
        this,
        "El encuentro con Galán",
        "Galán: He sido testigo de tu poder.\n\n"
        "Eren: Mientras exista la opresión, "
        "seguiré luchando por la libertad.\n\n"
        "Galán: Nuestra lucha apenas comienza. "
        "Debemos llegar a Zipaquirá."
        );

    completarNivel();
}

bool Juego::hayColisionCenital(qreal x, qreal y) const
{
    const QRectF cuerpo(
        x, y,
        jugadorCenital->rect().width(),
        jugadorCenital->rect().height()
        );

    for (const QGraphicsRectItem* columna : columnas)
    {
        if (cuerpo.intersects(columna->sceneBoundingRect()))
            return true;
    }

    return false;
}

void Juego::completarNivel()
{
    if (nivelCompletado || partidaTerminada)
        return;

    nivelCompletado = true;

    temporizador->stop();

    gestorAudio.detenerMusica();

    gestorAudio.reproducirEfecto(
        EfectoSonido::VICTORIA
        );

    izquierdaPresionada = false;
    derechaPresionada = false;
    arribaPresionada = false;
    abajoPresionada = false;

    if (nivelActual == 1)
    {
        QMessageBox::information(
            this,
            "Nivel completado",
            "¡El grito de la libertad!\n\n"
            "Has conseguido reunirte con José Antonio Galán.\n\n"
            "Próximo destino: Zipaquirá."
            );

        avanzarNivel();
    }
    else if (nivelActual == 2)
    {
        mostrarDesenlace();
    }
}

void Juego::gestionarDerrota()
{
    if (partidaTerminada || nivelCompletado)
        return;

    partidaTerminada = true;

    temporizador->stop();

    gestorAudio.detenerMusica();

    gestorAudio.reproducirEfecto(
        EfectoSonido::DERROTA
        );

    izquierdaPresionada = false;
    derechaPresionada = false;

    QMessageBox mensaje(this);

    mensaje.setWindowTitle("Has sido derrotado");

    if (nivelActual == 1)
    {
        mensaje.setText(
            "Eren ha caído en combate.\n\n"
            "La lucha por la libertad aún no termina."
            );
    }
    else
    {
        if (tiempoRestante <= 0)
        {
            mensaje.setText(
                "¡Se ha agotado el tiempo!\n\n"
                "No conseguiste llegar a Zipaquirá."
                );
        }
        else
        {
            mensaje.setText(
                "¡Eren ha sido interceptado!\n\n"
                "Debes esquivar los obstáculos."
                );
        }
    }

    QPushButton* botonReintentar = mensaje.addButton(
        "Reintentar",
        QMessageBox::AcceptRole
        );

    mensaje.addButton(
        "Salir",
        QMessageBox::RejectRole
        );

    mensaje.setDefaultButton(botonReintentar);

    mensaje.exec();

    if (mensaje.clickedButton() == botonReintentar) {
        reiniciarNivel();
    }
    else {
        window()->close();
    }
}

void Juego::limpiarNivel()
{
    temporizador->stop();

    izquierdaPresionada = false;
    derechaPresionada = false;
    arribaPresionada = false;
    abajoPresionada = false;

    escena->clear();
    obstaculosMoviles.clear();

    soldados.clear();
    proyectiles.clear();
    plataformas.clear();
    columnas.clear();

    jugador = nullptr;
    plataformaMovil = nullptr;
    galan = nullptr;

    jugadorCenital = nullptr;
    imagenJugadorCenital = nullptr;
    metaNivel2 = nullptr;
    textoTiempo = nullptr;

    tiempoRestante = 0;

    estadoEmboscada = EstadoEmboscada::ESPERANDO;
}

void Juego::reiniciarNivel()
{
    gestorAudio.detenerMusica();

    limpiarNivel();

    nivelCompletado = false;
    partidaTerminada = false;

    construirNivelActual();

    actualizarCamara();

    reproducirMusicaNivel();

    setFocus();

    reloj.restart();
    temporizador->start();

    if (nivelActual == 2)
        relojNivel2.start();
}

void Juego::construirNivelActual()
{
    switch (nivelActual)
    {
    case 1:
        construirNivel1();
        break;

    case 2:
        construirNivel2();
        break;
    }
}

void Juego::actualizarHorda()
{
    if (nivelActual != 1 ||
        !jugador ||
        jugador->obtenerVida() <= 0)
    {
        return;
    }

    switch (estadoEmboscada)
    {
    case EstadoEmboscada::ESPERANDO:

        if (jugador->obtenerCuerpoFisico().center().x()
            >= POSICION_EMBOSCADA)
        {
            int cantidad = 4;

            if (dificultadActual == Dificultad::FACIL)
                cantidad = 3;

            else if (dificultadActual == Dificultad::DIFICIL)
                cantidad = 5;

            generarOleada(cantidad, 0);

            estadoEmboscada =
                EstadoEmboscada::PRIMERA_OLEADA;

            qDebug() << "Primera oleada";
        }

        break;

    case EstadoEmboscada::PRIMERA_OLEADA:

        if (soldados.isEmpty())
        {
            int cantidadCuerpoACuerpo = 4;
            int cantidadDistancia = 3;

            if (dificultadActual == Dificultad::FACIL)
            {
                cantidadCuerpoACuerpo = 3;
                cantidadDistancia = 2;
            }
            else if (dificultadActual == Dificultad::DIFICIL)
            {
                cantidadCuerpoACuerpo = 6;
                cantidadDistancia = 4;
            }

            generarOleada(
                cantidadCuerpoACuerpo,
                cantidadDistancia
                );

            estadoEmboscada =
                EstadoEmboscada::SEGUNDA_OLEADA;

            qDebug() << "Segunda oleada";
        }

        break;

    case EstadoEmboscada::SEGUNDA_OLEADA:

        if (soldados.isEmpty())
        {
            crearSoldado(
                TipoSoldado::COMANDANTE,
                3500,
                ALTURA_PISO - 65
                );

            estadoEmboscada =
                EstadoEmboscada::COMANDANTE;

            qDebug() << "Aparece el comandante";

            if (!jugador->esTitan())
            {
                QMessageBox::information(
                    this,
                    "El comandante de la Corona",
                    "Comandante: ¡Ningún rebelde podrá detenerme!\n\n"
                    "Eren: Es demasiado fuerte... "
                    "Mis ataques no le hacen daño."
                    );

                reloj.restart();
            }
        }

        break;

    case EstadoEmboscada::COMANDANTE:

        if (soldados.isEmpty())
        {
            estadoEmboscada =
                EstadoEmboscada::SUPERADA;

            qDebug() << "Emboscada superada";
        }

        break;

    case EstadoEmboscada::SUPERADA:
        break;
    }
}

void Juego::generarOleada(int cantidadCuerpoACuerpo,
                          int cantidadDistancia)
{
    for (int i = 0; i < cantidadCuerpoACuerpo; ++i)
    {
        crearSoldado(
            TipoSoldado::CUERPO_A_CUERPO,
            2780 + i * 85,
            ALTURA_PISO - 45
            );
    }

    for (int i = 0; i < cantidadDistancia; ++i)
    {
        crearSoldado(
            TipoSoldado::DISTANCIA,
            2500 - i * 75,
            ALTURA_PISO - 45
            );
    }

    qDebug() << "Oleada generada:"
             << cantidadCuerpoACuerpo + cantidadDistancia
             << "soldados";
}

void Juego::drawBackground(QPainter* painter,
                           const QRectF& rect)
{
    if (nivelActual == 2)
    {
        QGraphicsView::drawBackground(painter, rect);

        if (fondoNivel2.isNull())
            return;

        painter->save();

        painter->setRenderHint(
            QPainter::SmoothPixmapTransform, false
            );

        const QRectF destino = escena->sceneRect();

        const QRectF origen(
            (fondoNivel2.width() - ANCHO_VISTA) / 2.0,
            (fondoNivel2.height() - ALTO_VISTA) / 2.0,
            ANCHO_VISTA,
            ALTO_VISTA
            );

        painter->drawPixmap(
            destino,
            fondoNivel2,
            origen
            );

        painter->restore();
        return;
    }

    if (fondoNivel1.isNull())
    {
        QGraphicsView::drawBackground(painter, rect);
        return;
    }

    painter->save();

    painter->setRenderHint(
        QPainter::SmoothPixmapTransform, false
        );

    painter->drawTiledPixmap(
        rect,
        fondoNivel1,
        rect.topLeft()
        );

    painter->restore();
}

void Juego::actualizarMovimientoCenital(qreal deltaTiempo)
{
    if (!jugadorCenital)
        return;

    qreal direccionX = 0;
    qreal direccionY = 0;

    if (izquierdaPresionada)
        direccionX -= 1;

    if (derechaPresionada)
        direccionX += 1;

    if (arribaPresionada)
        direccionY -= 1;

    if (abajoPresionada)
        direccionY += 1;

    if (direccionX == 0 && direccionY == 0)
        return;

    const qreal magnitud = qSqrt(
        direccionX * direccionX +
        direccionY * direccionY
        );

    direccionX /= magnitud;
    direccionY /= magnitud;

    const qreal desplazamiento =
        VELOCIDAD_CENITAL * deltaTiempo;

    const QRectF limites = escena->sceneRect();

    const qreal nuevaX = qBound(
        limites.left(),
        jugadorCenital->x() + direccionX * desplazamiento,
        limites.right() - jugadorCenital->rect().width()
        );

    const qreal nuevaY = qBound(
        limites.top(),
        jugadorCenital->y() + direccionY * desplazamiento,
        limites.bottom() - jugadorCenital->rect().height()
        );

    if (!hayColisionCenital(nuevaX, jugadorCenital->y()))
        jugadorCenital->setX(nuevaX);

    if (!hayColisionCenital(jugadorCenital->x(), nuevaY))
        jugadorCenital->setY(nuevaY);
}

void Juego::avanzarNivel()
{
    if (nivelActual != 1)
        return;

    nivelActual = 2;

    reiniciarNivel();
}

void Juego::crearObstaculoMovil(qreal x, qreal y,
                                qreal ancho, qreal alto,
                                qreal amplitud, qreal periodo)
{
    PlataformaMovil* obstaculo = new PlataformaMovil(
        x, y, ancho, alto,
        amplitud, periodo, false
        );

    escena->addItem(obstaculo);
    obstaculosMoviles.push_back(obstaculo);
}

void Juego::cargarSpritesCenitales()
{
    const QPixmap sprites(
        ":/sprites/Momento_ll/sprites/ErenCenital.png"
        );

    if (sprites.width() != TAM_FRAME_CENITAL * 4 ||
        sprites.height() != TAM_FRAME_CENITAL * 4)
    {
        throw std::runtime_error(
            "Hoja de sprites cenitales invalida"
            );
    }

    for (int fila = 0; fila < 4; ++fila)
    {
        for (int columna = 0; columna < 4; ++columna)
        {
            fotogramasCenitales[fila][columna] =
                sprites.copy(
                           columna * TAM_FRAME_CENITAL,
                           fila * TAM_FRAME_CENITAL,
                           TAM_FRAME_CENITAL,
                           TAM_FRAME_CENITAL
                           ).scaled(
                        LADO_SPRITE_CENITAL,
                        LADO_SPRITE_CENITAL,
                        Qt::KeepAspectRatio,
                        Qt::FastTransformation
                        );
        }
    }
}

void Juego::actualizarAnimacionCenital(
    qreal deltaTiempo,
    qreal desplazamientoX,
    qreal desplazamientoY)
{
    if (!imagenJugadorCenital)
        return;

    const int filaAnterior = filaCenital;
    const int fotogramaAnterior = fotogramaCenital;

    const bool caminando =
        desplazamientoX != 0 ||
        desplazamientoY != 0;

    if (!caminando)
    {
        fotogramaCenital = 0;
        tiempoAnimacionCenital = 0;
    }
    else
    {
        if (qAbs(desplazamientoX) >=
            qAbs(desplazamientoY))
        {
            filaCenital =
                desplazamientoX < 0 ? 1 : 2;
        }
        else
        {
            filaCenital =
                desplazamientoY < 0 ? 3 : 0;
        }

        if (fotogramaCenital == 0)
            fotogramaCenital = 1;

        tiempoAnimacionCenital += deltaTiempo;

        if (tiempoAnimacionCenital >=
            DURACION_FRAME_CENITAL)
        {
            tiempoAnimacionCenital -=
                DURACION_FRAME_CENITAL;

            fotogramaCenital =
                fotogramaCenital % 3 + 1;
        }
    }

    if (filaAnterior != filaCenital ||
        fotogramaAnterior != fotogramaCenital)
    {
        imagenJugadorCenital->setPixmap(
            fotogramasCenitales
                [filaCenital][fotogramaCenital]
            );
    }
}

void Juego::actualizarObstaculosMoviles(qreal deltaTiempo)
{
    for (PlataformaMovil* obstaculo : obstaculosMoviles)
    {
        obstaculo->actualizar(deltaTiempo);
    }
}

void Juego::reproducirMusicaNivel()
{
    const QUrl ruta(
        nivelActual == 1
            ? "qrc:/sonidos/Momento_ll/sonidos/FondoNivel1.mp3"
            : "qrc:/sonidos/Momento_ll/sonidos/FondoNivel2.mp3"
        );

    gestorAudio.reproducirMusica(ruta);
}

void Juego::mostrarDesenlace()
{
    partidaTerminada = true;

    limpiarNivel();

    escena->setSceneRect(
        0, 0, ANCHO_VISTA, ALTO_VISTA
        );

    fitInView(
        escena->sceneRect(),
        Qt::KeepAspectRatio
        );

    mostrarEscenaFinal(0);
}

void Juego::mostrarEscenaFinal(int indice)
{
    static const QString titulos[] = {
        "La llegada a Zipaquirá",
        "Las Capitulaciones",
        "La lucha continúa"
    };

    static const QString textos[] = {
        "Tras superar las patrullas de la Corona, "
        "Eren consigue llegar a Zipaquirá.\n\n"
        "La esperanza de los comuneros permanece viva.",

        "En 1781, la presión de los comuneros obligó "
        "a las autoridades coloniales a negociar.\n\n"
        "Así nacieron las Capitulaciones de Zipaquirá.",

        "Aunque posteriormente los acuerdos fueron "
        "desconocidos por las autoridades, "
        "el espíritu de resistencia permaneció vivo.\n\n"
        "La libertad no se concede. Se conquista."
    };

    escena->clear();

    escena->addRect(
        escena->sceneRect(),
        QPen(Qt::NoPen),
        QBrush(QColor(20, 24, 32))
        );

    escena->addRect(
        25, 25,
        ANCHO_VISTA - 50,
        ALTO_VISTA - 50,
        QPen(QColor(140, 117, 72)),
        QBrush(Qt::NoBrush)
        );

    QGraphicsTextItem* titulo = escena->addText(
        titulos[indice],
        QFont("Georgia", 28, QFont::Bold)
        );

    titulo->setDefaultTextColor(
        QColor(223, 187, 115)
        );

    titulo->setPos(
        (ANCHO_VISTA - titulo->boundingRect().width()) / 2.0,
        120
        );

    QGraphicsTextItem* texto = escena->addText(
        QString(),
        QFont("Georgia", 18)
        );

    texto->setDefaultTextColor(Qt::white);
    texto->setTextWidth(620);

    QString contenido = textos[indice].toHtmlEscaped();
    contenido.replace("\n", "<br>");

    texto->setHtml(
        "<div align='center'>" +
        contenido +
        "</div>"
        );

    texto->setPos(
        (ANCHO_VISTA - 620) / 2.0,
        220
        );

    if (indice < 2)
    {
        QTimer::singleShot(
            8000, this,
            [this, indice]()
            {
                mostrarEscenaFinal(indice + 1);
            }
            );
    }
    else
    {
        QTimer::singleShot(
            10000, this,
            [this]()
            {
                QMessageBox::information(
                    this,
                    "¡Misión cumplida!",
                    "REBELIÓN DE LOS COMUNEROS\n\n"
                    "Has completado el videojuego.\n\n"
                    "Informática II - 2026-2\n"
                    "Universidad de Antioquia\n\n"
                    "Gracias por jugar."
                    );

                window()->close();
            }
            );
    }
}
