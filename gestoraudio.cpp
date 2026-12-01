#include "gestoraudio.h"
#include <QUrl>
#include <QFile>
#include <QDir>
#include <QDirIterator>
#include <QCoreApplication>
#include <QDebug>

GestorAudio::GestorAudio(QObject* parent)
    : QObject(parent),
    reproductorMusica(new QMediaPlayer(this)),
    efectoClic(new QSoundEffect(this)),
    efectoAgua(new QSoundEffect(this)),
    efectoImpacto(new QSoundEffect(this)),
    volumenMusica(70),
    volumenEfectos(80),
    musicaSilenciada(false),
    efectosSilenciados(false),
    musicaCargada(false) {

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    salidaMusica = new QAudioOutput(this);
    salidaMusica->setMuted(false);
    reproductorMusica->setAudioOutput(salidaMusica);
    reproductorMusica->setLoops(QMediaPlayer::Infinite);
#else
    connect(reproductorMusica, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus estado) {
        if (estado == QMediaPlayer::EndOfMedia && !musicaSilenciada && volumenMusica > 0) {
            reproductorMusica->play();
        }
    });
#endif

    cargarEfecto(efectoClic, "clic.wav");
    cargarEfecto(efectoAgua, "agua.wav");
    cargarEfecto(efectoImpacto, "impacto.wav");

    aplicarVolumenMusica();
    aplicarVolumenEfectos();
}

GestorAudio::~GestorAudio() {
    reproductorMusica->stop();
}

void GestorAudio::cargarEfecto(QSoundEffect* efecto, const QString& nombreArchivo) {
    const char* prefijosQrc[] = {
        ":/new/prefix1/sonidos/",
        ":/new/prefix1/imagenes/",
        ":/new/prefix1/"
    };
    for (int i = 0; i < 3; i++) {
        QString ruta = QString(prefijosQrc[i]) + nombreArchivo;
        if (QFile::exists(ruta)) {
            efecto->setSource(QUrl("qrc" + ruta));
            return;
        }
    }

    QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
    for (int b = 0; b < 2; b++) {
        QDir dir(bases[b]);
        for (int niv = 0; niv < 5; niv++) {
            QString sub[2] = { dir.filePath("sonidos"), dir.filePath("imagenes") };
            for (int s = 0; s < 2; s++) {
                QString ruta = sub[s] + "/" + nombreArchivo;
                if (QFile::exists(ruta)) {
                    efecto->setSource(QUrl::fromLocalFile(ruta));
                    return;
                }
            }
            if (!dir.cdUp()) break;
        }
    }
}

QString GestorAudio::buscarRutaMusica() const {
    const char* rutasQrc[] = {
        ":/new/prefix1/sonidos/musica.mp3",
        ":/new/prefix1/sonidos/pirates.mp3",
        ":/new/prefix1/imagenes/musica.mp3"
    };
    for (int i = 0; i < 3; i++) {
        if (QFile::exists(rutasQrc[i])) {
            return QString(rutasQrc[i]);
        }
    }

    QDirIterator itQrc(":/new/prefix1", QDirIterator::Subdirectories);
    while (itQrc.hasNext()) {
        QString archivo = itQrc.next();
        QString lower = archivo.toLower();
        if ((lower.endsWith(".mp3") || lower.endsWith(".wav") || lower.endsWith(".ogg")) &&
            (lower.contains("pirates") || lower.contains("musica") || lower.contains("sound"))) {
            return archivo;
        }
    }

    QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
    for (int b = 0; b < 2; b++) {
        QDir dir(bases[b]);
        for (int niv = 0; niv < 5; niv++) {
            QString sub[2] = { dir.filePath("imagenes"), dir.filePath("sonidos") };
            for (int s = 0; s < 2; s++) {
                if (QDir(sub[s]).exists()) {
                    QDirIterator it(sub[s], QDir::Files);
                    while (it.hasNext()) {
                        QString f = it.next();
                        QString lower = f.toLower();
                        if ((lower.endsWith(".mp3") || lower.endsWith(".wav") || lower.endsWith(".ogg")) &&
                            (lower.contains("pirates") || lower.contains("musica"))) {
                            return f;
                        }
                    }
                }
            }
            if (!dir.cdUp()) break;
        }
    }

    return "";
}

void GestorAudio::iniciarMusica(const QString& ruta) {
    if (!QFile::exists(ruta)) {
        return;
    }

    QUrl url = ruta.startsWith(":/") ? QUrl("qrc" + ruta) : QUrl::fromLocalFile(ruta);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    reproductorMusica->setSource(url);
#else
    reproductorMusica->setMedia(url);
#endif
    musicaCargada = true;
    aplicarVolumenMusica();
}

void GestorAudio::iniciarMusicaPirates() {
    QString ruta = buscarRutaMusica();
    if (!ruta.isEmpty()) {
        qDebug() << "Musica cargada desde:" << ruta;
        iniciarMusica(ruta);
    } else {
        qDebug() << "No se encontro el archivo de musica de Pirates of the Caribbean.";
    }
}

void GestorAudio::aplicarVolumenMusica() {
    int volEfectivo = (musicaSilenciada) ? 0 : volumenMusica;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    salidaMusica->setMuted(volEfectivo == 0);
    salidaMusica->setVolume(volEfectivo / 100.0f);
#else
    reproductorMusica->setVolume(volEfectivo);
#endif
    if (musicaCargada) {
        if (volEfectivo == 0) {
            reproductorMusica->pause();
        } else {
            reproductorMusica->play();
        }
    }
}

void GestorAudio::aplicarVolumenEfectos() {
    double volEfectivo = (efectosSilenciados) ? 0.0 : (volumenEfectos / 100.0);
    efectoClic->setVolume(volEfectivo);
    efectoAgua->setVolume(volEfectivo);
    efectoImpacto->setVolume(volEfectivo);
}

void GestorAudio::reproducirClic() {
    if (!efectosSilenciados && volumenEfectos > 0 && !efectoClic->source().isEmpty()) {
        efectoClic->play();
    }
}

void GestorAudio::reproducirAgua() {
    if (!efectosSilenciados && volumenEfectos > 0 && !efectoAgua->source().isEmpty()) {
        efectoAgua->play();
    }
}

void GestorAudio::reproducirImpacto() {
    if (!efectosSilenciados && volumenEfectos > 0 && !efectoImpacto->source().isEmpty()) {
        efectoImpacto->play();
    }
}

void GestorAudio::setVolumenMusica(int valor) {
    if (valor < 0) valor = 0;
    if (valor > 100) valor = 100;
    volumenMusica = valor;
    musicaSilenciada = (volumenMusica == 0);
    aplicarVolumenMusica();
}

void GestorAudio::setVolumenEfectos(int valor) {
    if (valor < 0) valor = 0;
    if (valor > 100) valor = 100;
    volumenEfectos = valor;
    efectosSilenciados = (volumenEfectos == 0);
    aplicarVolumenEfectos();
}

void GestorAudio::alternarMuteMusica() {
    musicaSilenciada = !musicaSilenciada;
    if (!musicaSilenciada && volumenMusica == 0) {
        volumenMusica = 50;
    }
    aplicarVolumenMusica();
}

void GestorAudio::alternarMuteEfectos() {
    efectosSilenciados = !efectosSilenciados;
    if (!efectosSilenciados && volumenEfectos == 0) {
        volumenEfectos = 50;
    }
    aplicarVolumenEfectos();
}

int GestorAudio::getVolumenMusica() const { return volumenMusica; }
int GestorAudio::getVolumenEfectos() const { return volumenEfectos; }
bool GestorAudio::estaMusicaSilenciada() const { return musicaSilenciada || volumenMusica == 0; }
bool GestorAudio::estanEfectosSilenciados() const { return efectosSilenciados || volumenEfectos == 0; }
bool GestorAudio::estaAudioGeneralSilenciado() const { return estaMusicaSilenciada() && estanEfectosSilenciados(); }