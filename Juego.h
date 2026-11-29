#ifndef JUEGO_H
#define JUEGO_H

#include "PlataformaMovil.h"
#include "Soldado.h"
#include "GestorAudio.h"

#include <QGraphicsView>
#include <QElapsedTimer>
#include <QPixmap>
#include <vector>

enum class TipoSoldado;
class QGraphicsRectItem;
class QGraphicsScene;
class QKeyEvent;
class QTimer;
class Jugador;
class Soldado;
class Proyectil;
class PersonajeNoJugable;
class QGraphicsTextItem;

class Juego : public QGraphicsView
{
public:
    explicit Juego(Dificultad dificultad,
                   QWidget *parent = nullptr);
protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    enum class EstadoEmboscada {
        ESPERANDO,
        PRIMERA_OLEADA,
        SEGUNDA_OLEADA,
        COMANDANTE,
        SUPERADA
    };

    EstadoEmboscada estadoEmboscada =
        EstadoEmboscada::ESPERANDO;

    const Dificultad dificultadActual;
    int nivelActual = 1;

    void construirNivelActual();
    void actualizarJuego();

    void construirNivel1();
    void construirNivel2();

    void actualizarNivel1(qreal deltaTiempo);
    void actualizarNivel2(qreal deltaTiempo);

    void actualizarMovimientoCenital(qreal deltaTiempo);
    void avanzarNivel();

    void construirZonaSocorro();
    void construirZonaResistencia();
    void construirZonaObstaculos();
    void construirZonaEncuentro();

    void actualizarHorda();

    void generarOleada(int cantidadCuerpoACuerpo,
                       int cantidadDistancia);

    void actualizarCamara();
    void crearSoldado(TipoSoldado tipo, qreal x, qreal y);
    void crearPlataforma(qreal x, qreal y,
                         qreal ancho, qreal alto);

    void crearColumna(qreal x, qreal y,
                      qreal ancho, qreal alto);
    void interactuarConGalan();
    void completarNivel();
    void gestionarDerrota();
    void limpiarNivel();
    void reiniciarNivel();
    void drawBackground(QPainter* painter,
                        const QRectF& rect) override;
    void crearObstaculoMovil(qreal x, qreal y,
                             qreal ancho, qreal alto,
                             qreal amplitud, qreal periodo);

    void actualizarObstaculosMoviles(qreal deltaTiempo);

    bool izquierdaPresionada = false;
    bool derechaPresionada = false;
    bool jugadorCercaDeGalan() const;
    bool nivelCompletado = false;
    bool partidaTerminada = false;
    bool arribaPresionada = false;
    bool abajoPresionada = false;
    bool hayColisionCenital(qreal x, qreal y) const;

    QPixmap fondoNivel1;
    QPixmap texturaCaja;
    QPixmap texturaMuro;

    QGraphicsRectItem* jugadorCenital = nullptr;
    QGraphicsRectItem* metaNivel2 = nullptr;
    QGraphicsTextItem* textoTiempo = nullptr;
    QElapsedTimer relojNivel2;

    QElapsedTimer reloj;
    QGraphicsScene *escena;
    std::vector<QGraphicsRectItem*> plataformas;
    std::vector<QGraphicsRectItem*> columnas;
    PlataformaMovil* plataformaMovil = nullptr;
    Jugador *jugador = nullptr;
    QVector<Soldado*> soldados;
    QTimer *temporizador;
    std::vector<Proyectil*> proyectiles;
    std::vector<PlataformaMovil*> obstaculosMoviles;
    PersonajeNoJugable* galan = nullptr;
    GestorAudio gestorAudio;

    qreal tiempoRestante = 0;

    static constexpr qreal POSICION_EMBOSCADA = 2650;
    static constexpr qreal DURACION_NIVEL2 = 90.0;
    static constexpr qreal VELOCIDAD_CENITAL = 150.0;

    static constexpr int ANCHO_VISTA = 800;
    static constexpr int ALTO_VISTA = 600;
    static constexpr int ANCHO_NIVEL1 = 4000;
    static constexpr int ALTURA_PISO = 560;

};

#endif // JUEGO_H