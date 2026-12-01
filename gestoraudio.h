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
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QAudioOutput* salidaMusica;
#endif
    QSoundEffect* efectoClic;
    QSoundEffect* efectoAgua;
    QSoundEffect* efectoImpacto;

    int volumenMusica;
    int volumenEfectos;
    bool musicaSilenciada;
    bool efectosSilenciados;
    bool musicaCargada;

    void aplicarVolumenMusica();
    void aplicarVolumenEfectos();
    void cargarEfecto(QSoundEffect* efecto, const QString& nombreArchivo);
    QString buscarRutaMusica() const;

public:
    explicit GestorAudio(QObject* parent = nullptr);
    ~GestorAudio() override;

    void iniciarMusica(const QString& ruta);
    void iniciarMusicaPirates();
    void reproducirClic();
    void reproducirAgua();
    void reproducirImpacto();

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