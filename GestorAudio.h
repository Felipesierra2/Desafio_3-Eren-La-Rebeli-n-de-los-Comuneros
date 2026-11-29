#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QUrl>

enum class EfectoSonido
{
    ATAQUE,
    IMPACTO,
    DISPARO,
    TRANSFORMACION,
    VICTORIA,
    DERROTA,
    CANTIDAD
};

class GestorAudio
{
public:
    GestorAudio();

    void reproducirMusica(const QUrl& ruta);
    void reproducirEfecto(EfectoSonido efecto);
    void detenerMusica();

private:
    QAudioOutput salidaAudio;
    QMediaPlayer reproductorMusica;
    QSoundEffect efectos[
        static_cast<int>(EfectoSonido::CANTIDAD)
    ];

    void cargarEfectos();
};

#endif // GESTORAUDIO_H
