#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QSoundEffect>
#include <QString>

class GestorAudio : public QObject {
    Q_OBJECT

private:
    QMediaPlayer* reproductorMusica;
    QMediaPlayer* reproductorDisparo;
    QMediaPlayer* reproductorAgua;
    QMediaPlayer* reproductorImpacto;
    QMediaPlayer* reproductorHundido;
    QMediaPlayer* reproductorClicMP3;

    QAudioOutput* salidaMusica;
    QAudioOutput* salidaDisparo;
    QAudioOutput* salidaAgua;
    QAudioOutput* salidaImpacto;
    QAudioOutput* salidaHundido;
    QAudioOutput* salidaClicMP3;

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
    bool clicMP3Cargado;

    void aplicarVolumenMusica();
    void aplicarVolumenEfectos();
    void cargarClic();
    void cargarEfectoMedia(QMediaPlayer* player, bool& cargado, const char* nombre1, const char* nombre2);
    void reproducirEfecto(QMediaPlayer* player, bool cargado);
    QString buscarMusicaEnRecursos() const;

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
    void detenerEfectosCombate();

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

#endif //GESTORAUDIO_H