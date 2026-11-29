#include "GestorAudio.h"

GestorAudio::GestorAudio()
{
    reproductorMusica.setAudioOutput(&salidaAudio);

    salidaAudio.setVolume(0.25f);

    reproductorMusica.setLoops(QMediaPlayer::Infinite);

    cargarEfectos();
}

void GestorAudio::reproducirMusica(const QUrl& ruta)
{
    if (reproductorMusica.source() != ruta)
        reproductorMusica.setSource(ruta);

    reproductorMusica.play();
}

void GestorAudio::detenerMusica()
{
    reproductorMusica.stop();
}

void GestorAudio::cargarEfectos()
{
    const char* rutas[] = {
        "qrc:/sonidos/Momento_ll/sonidos/Ataque.wav",
        "qrc:/sonidos/Momento_ll/sonidos/Impacto.wav",
        "qrc:/sonidos/Momento_ll/sonidos/Disparo.wav",
        "qrc:/sonidos/Momento_ll/sonidos/Transformacion.wav",
        "qrc:/sonidos/Momento_ll/sonidos/Victoria.wav",
        "qrc:/sonidos/Momento_ll/sonidos/Derrota.wav"
    };

    for (int i = 0;
         i < static_cast<int>(EfectoSonido::CANTIDAD);
         ++i)
    {
        efectos[i].setSource(QUrl(rutas[i]));
        efectos[i].setVolume(0.60f);
        efectos[i].setLoopCount(1);
    }
}

void GestorAudio::reproducirEfecto(EfectoSonido efecto)
{
    const int indice = static_cast<int>(efecto);

    if (indice < 0 ||
        indice >= static_cast<int>(EfectoSonido::CANTIDAD))
    {
        return;
    }

    if (efectos[indice].isLoaded())
        efectos[indice].play();
}

