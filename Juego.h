#ifndef JUEGO_H
#define JUEGO_H

#include "PlataformaMovil.h"
#include "Soldado.h"
#include <QGraphicsView>
#include <QElapsedTimer>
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

class Juego : public QGraphicsView
{
public:
    explicit Juego(Dificultad dificultad,
                   QWidget *parent = nullptr);
protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    const Dificultad dificultadActual;
    int nivelActual = 1;

    void construirNivelActual();
    void actualizarJuego();

    void construirNivel1();
    void construirZonaSocorro();
    void construirZonaResistencia();
    void construirZonaObstaculos();
    void construirZonaEncuentro();

    void actualizarHorda();
    void generarHorda();

    bool hordaGenerada = false;

    static constexpr qreal POSICION_EMBOSCADA = 2650;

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

    bool izquierdaPresionada = false;
    bool derechaPresionada = false;
    bool jugadorCercaDeGalan() const;
    bool nivelCompletado = false;
    bool partidaTerminada = false;

    QElapsedTimer reloj;
    QGraphicsScene *escena;
    std::vector<QGraphicsRectItem*> plataformas;
    std::vector<QGraphicsRectItem*> columnas;
    PlataformaMovil* plataformaMovil = nullptr;
    Jugador *jugador = nullptr;
    QVector<Soldado*> soldados;
    QTimer *temporizador;
    std::vector<Proyectil*> proyectiles;

    PersonajeNoJugable* galan = nullptr;

    static constexpr int ANCHO_VISTA = 800;
    static constexpr int ALTO_VISTA = 600;
    static constexpr int ANCHO_NIVEL1 = 3200;
    static constexpr int ALTURA_PISO = 560;
};

#endif // JUEGO_H
