#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QMediaPlayer>
#include <QSoundEffect>
#include <QString>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#endif

class GestorAudio : public QObject {
    Q_OBJECT

private:
    QMediaPlayer* reproductorMusica;
    QMediaPlayer* reproductorDisparo;
    QMediaPlayer* reproductorAgua;
    QMediaPlayer* reproductorImpacto;
    QMediaPlayer* reproductorHundido;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QAudioOutput* salidaMusica;
    QAudioOutput* salidaDisparo;
    QAudioOutput* salidaAgua;
    QAudioOutput* salidaImpacto;
    QAudioOutput* salidaHundido;
#endif
    QSoundEffect* efectoClic;

    int volumenMusica;
    int volumenEfectos;
    bool musicaSilenciada;
    bool efectosSilenciados;
    bool musicaCargada;
    bool disparoCargado;
    bool aguaCargado;
    bool impactoCargado;
    bool hundidoCargado;

    void aplicarVolumenMusica();
    void aplicarVolumenEfectos();
    void cargarEfecto(QSoundEffect* efecto, const QString& nombreArchivo);
    void cargarSonidoMedia(QMediaPlayer* reproductor, bool& banderaCargado,
                           const char* nombre1, const char* nombre2, const char* tagTemp);
    QString buscarRutaMusica() const;

public:
    explicit GestorAudio(QObject* parent = nullptr);
    ~GestorAudio() override;

    void iniciarMusica(const QString& ruta);
    void iniciarMusicaPirates();
    void reproducirClic();
    void reproducirDisparo();
    void reproducirAgua();
    void reproducirImpacto();
    void reproducirHundido();

    bool tieneDisparo() const;

    void setVolumenMusica(int valor);
    void setVolumenEfectos(int valor);
    void alternarMuteMusica();
    void alternarMuteEfectos();

    int getVolumenMusica() const;
    int getVolumenEfectos() const;
    bool estaMusicaSilenciada() const;
    bool estanEfectosSilenciados() const;
    bool estaAudioGeneralSilenciado() const;
};

#endif