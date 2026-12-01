#include "gestoraudio.h"
#include <QUrl>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QDirIterator>
#include <QCoreApplication>
#include <QStandardPaths>
#include <QTimer>
#include <QDebug>

#if QT_VERSION >= QT_VERSION_CHECK(6, 2, 0)
#include <QMediaDevices>
#include <QAudioDevice>
#endif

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
#if QT_VERSION >= QT_VERSION_CHECK(6, 2, 0)
    salidaMusica = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    qDebug() << "Dispositivo de audio:" << QMediaDevices::defaultAudioOutput().description();
#else
    salidaMusica = new QAudioOutput(this);
#endif
    salidaMusica->setMuted(false);
    reproductorMusica->setAudioOutput(salidaMusica);
    reproductorMusica->setLoops(QMediaPlayer::Infinite);

    connect(reproductorMusica, &QMediaPlayer::errorOccurred, this, [](QMediaPlayer::Error err, const QString& msg) {
        qDebug() << "ERROR QMediaPlayer:" << err << msg;
    });
    connect(reproductorMusica, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus st) {
        qDebug() << "MediaStatus:" << st;
        if ((st == QMediaPlayer::LoadedMedia || st == QMediaPlayer::BufferedMedia) &&
            !musicaSilenciada && volumenMusica > 0 &&
            reproductorMusica->playbackState() != QMediaPlayer::PlayingState) {
            reproductorMusica->play();
        }
    });
    connect(reproductorMusica, &QMediaPlayer::playbackStateChanged, this, [](QMediaPlayer::PlaybackState state) {
        qDebug() << "PlaybackState:" << state;
    });
#else
    connect(reproductorMusica, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error), this, [this](QMediaPlayer::Error err) {
        qDebug() << "ERROR QMediaPlayer:" << err << reproductorMusica->errorString();
    });
    connect(reproductorMusica, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus estado) {
        if ((estado == QMediaPlayer::LoadedMedia || estado == QMediaPlayer::EndOfMedia) &&
            !musicaSilenciada && volumenMusica > 0) {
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
        for (int niv = 0; niv < 6; niv++) {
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
    auto esArchivoNoImagen = [](const QString& ruta) -> bool {
        QString lower = ruta.toLower();
        if (lower.endsWith(".png") || lower.endsWith(".jpg") || lower.endsWith(".jpeg") ||
            lower.endsWith(".bmp") || lower.endsWith(".gif") || lower.endsWith(".webp") ||
            lower.endsWith(".qrc") || lower.endsWith(".txt") || lower.endsWith(".cpp") ||
            lower.endsWith(".h") || lower.endsWith("clic.wav") || lower.endsWith("agua.wav") ||
            lower.endsWith("impacto.wav")) {
            return false;
        }
        if (lower.contains("pirates") || lower.contains("caribbean") || lower.contains("musica") || lower.contains("sound")) {
            return true;
        }
        return lower.endsWith(".mp3") || lower.endsWith(".wav") || lower.endsWith(".ogg") ||
               lower.endsWith(".m4a") || lower.endsWith(".aac") || lower.endsWith(".wma") ||
               lower.endsWith(".flac") || lower.endsWith(".opus") || lower.endsWith(".webm");
    };

    // 1. Buscar en disco (carpetas imagenes / sonidos)
    QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
    for (int b = 0; b < 2; b++) {
        QDir dir(bases[b]);
        for (int niv = 0; niv < 6; niv++) {
            QString sub[2] = { dir.filePath("imagenes"), dir.filePath("sonidos") };
            for (int s = 0; s < 2; s++) {
                if (QDir(sub[s]).exists()) {
                    QDirIterator it(sub[s], QDir::Files);
                    while (it.hasNext()) {
                        QString f = it.next();
                        if (esArchivoNoImagen(f)) {
                            return f;
                        }
                    }
                }
            }
            if (!dir.cdUp()) break;
        }
    }

    // 2. Buscar en recursos embebidos (:/...)
    QDirIterator itQrc(":/", QDirIterator::Subdirectories);
    while (itQrc.hasNext()) {
        QString archivo = itQrc.next();
        if (archivo.startsWith(":/qt-project.org")) continue;
        if (esArchivoNoImagen(archivo)) {
            return archivo;
        }
    }

    return "";
}

void GestorAudio::iniciarMusica(const QString& ruta) {
    QString rutaObjetivo = ruta;
    if (!QFile::exists(rutaObjetivo)) {
        rutaObjetivo = buscarRutaMusica();
    }
    if (rutaObjetivo.isEmpty() || !QFile::exists(rutaObjetivo)) {
        qDebug() << "MUSICA: No se encontro archivo de audio en disco ni en recursos.";
        return;
    }

    QString rutaReproducible = rutaObjetivo;
    if (rutaObjetivo.startsWith(":/")) {
        QFileInfo info(rutaObjetivo);
        QString ext = info.suffix().isEmpty() ? "mp3" : info.suffix();
        QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
        QString tempRuta = tempDir + "/battleship_pirates_bgm." + ext;

        QFile::remove(tempRuta);
        if (QFile::copy(rutaObjetivo, tempRuta)) {
            QFile::setPermissions(tempRuta, QFile::ReadOwner | QFile::WriteOwner);
            rutaReproducible = tempRuta;
        }
    }

    QUrl url = rutaReproducible.startsWith(":/") ? QUrl("qrc" + rutaReproducible) : QUrl::fromLocalFile(rutaReproducible);
    qDebug() << "MUSICA cargando:" << url << "Tamano bytes:" << QFileInfo(rutaReproducible).size();

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    reproductorMusica->setSource(url);
#else
    reproductorMusica->setMedia(url);
#endif
    musicaCargada = true;

    QTimer::singleShot(150, this, [this]() {
        aplicarVolumenMusica();
    });
}

void GestorAudio::iniciarMusicaPirates() {
    iniciarMusica("");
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
