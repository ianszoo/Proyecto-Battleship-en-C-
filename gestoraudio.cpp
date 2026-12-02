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
    reproductorDisparo(new QMediaPlayer(this)),
    reproductorAgua(new QMediaPlayer(this)),
    reproductorImpacto(new QMediaPlayer(this)),
    reproductorHundido(new QMediaPlayer(this)),
    efectoClic(new QSoundEffect(this)),
    volumenMusica(70),
    volumenEfectos(80),
    musicaSilenciada(false),
    efectosSilenciados(false),
    musicaCargada(false),
    disparoCargado(false),
    aguaCargado(false),
    impactoCargado(false),
    hundidoCargado(false) {

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#if QT_VERSION >= QT_VERSION_CHECK(6, 2, 0)
    salidaMusica = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    salidaDisparo = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    salidaAgua = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    salidaImpacto = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
    salidaHundido = new QAudioOutput(QMediaDevices::defaultAudioOutput(), this);
#else
    salidaMusica = new QAudioOutput(this);
    salidaDisparo = new QAudioOutput(this);
    salidaAgua = new QAudioOutput(this);
    salidaImpacto = new QAudioOutput(this);
    salidaHundido = new QAudioOutput(this);
#endif
    salidaMusica->setMuted(false);
    salidaDisparo->setMuted(false);
    salidaAgua->setMuted(false);
    salidaImpacto->setMuted(false);
    salidaHundido->setMuted(false);

    reproductorMusica->setAudioOutput(salidaMusica);
    reproductorMusica->setLoops(QMediaPlayer::Infinite);
    reproductorDisparo->setAudioOutput(salidaDisparo);
    reproductorAgua->setAudioOutput(salidaAgua);
    reproductorImpacto->setAudioOutput(salidaImpacto);
    reproductorHundido->setAudioOutput(salidaHundido);

    connect(reproductorMusica, &QMediaPlayer::errorOccurred, this, [](QMediaPlayer::Error err, const QString& msg) {
        qDebug() << "ERROR QMediaPlayer:" << err << msg;
    });
    connect(reproductorMusica, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus st) {
        if ((st == QMediaPlayer::LoadedMedia || st == QMediaPlayer::BufferedMedia) &&
            !musicaSilenciada && volumenMusica > 0 &&
            reproductorMusica->playbackState() != QMediaPlayer::PlayingState) {
            reproductorMusica->play();
        }
    });
#else
    connect(reproductorMusica, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus estado) {
        if ((estado == QMediaPlayer::LoadedMedia || estado == QMediaPlayer::EndOfMedia) &&
            !musicaSilenciada && volumenMusica > 0) {
            reproductorMusica->play();
        }
    });
#endif

    cargarEfecto(efectoClic, "clic.wav");
    cargarSonidoMedia(reproductorDisparo, disparoCargado, "disparo", "disparo_sonido", "disparo");
    cargarSonidoMedia(reproductorAgua, aguaCargado, "splash_agua_sonido", "agua", "agua");
    cargarSonidoMedia(reproductorImpacto, impactoCargado, "explosion_sonido", "impacto", "impacto");
    cargarSonidoMedia(reproductorHundido, hundidoCargado, "barco_hundiendose_sonido", "hundido", "hundido");

    aplicarVolumenMusica();
    aplicarVolumenEfectos();
}

GestorAudio::~GestorAudio() {
    reproductorMusica->stop();
    reproductorDisparo->stop();
    reproductorAgua->stop();
    reproductorImpacto->stop();
    reproductorHundido->stop();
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

void GestorAudio::cargarSonidoMedia(QMediaPlayer* reproductor, bool& banderaCargado,
                                    const char* nombre1, const char* nombre2, const char* tagTemp) {
    const char* ext[] = { ".mp3", ".wav", ".ogg", ".m4a", ".aac", ".wma", ".flac" };
    const char* prefijosQrc[] = {
        ":/new/prefix1/sonidos/",
        ":/new/prefix1/imagenes/",
        ":/new/prefix1/"
    };
    const char* nombres[2] = { nombre1, nombre2 };

    QString rutaEncontrada = "";

    for (int n = 0; n < 2 && rutaEncontrada.isEmpty(); n++) {
        if (nombres[n] == nullptr) continue;
        for (int p = 0; p < 3 && rutaEncontrada.isEmpty(); p++) {
            for (int e = 0; e < 7; e++) {
                QString ruta = QString(prefijosQrc[p]) + nombres[n] + ext[e];
                if (QFile::exists(ruta)) {
                    rutaEncontrada = ruta;
                    break;
                }
            }
        }
    }

    if (rutaEncontrada.isEmpty()) {
        QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
        for (int b = 0; b < 2 && rutaEncontrada.isEmpty(); b++) {
            QDir dir(bases[b]);
            for (int niv = 0; niv < 6 && rutaEncontrada.isEmpty(); niv++) {
                QString sub[2] = { dir.filePath("sonidos"), dir.filePath("imagenes") };
                for (int s = 0; s < 2 && rutaEncontrada.isEmpty(); s++) {
                    for (int n = 0; n < 2 && rutaEncontrada.isEmpty(); n++) {
                        if (nombres[n] == nullptr) continue;
                        for (int e = 0; e < 7; e++) {
                            QString ruta = sub[s] + "/" + nombres[n] + ext[e];
                            if (QFile::exists(ruta)) {
                                rutaEncontrada = ruta;
                                break;
                            }
                        }
                    }
                }
                if (!dir.cdUp()) break;
            }
        }
    }

    if (rutaEncontrada.isEmpty()) {
        qDebug() << "SFX no encontrado:" << nombre1 << "/" << nombre2;
        return;
    }

    QString rutaFinal = rutaEncontrada;
    if (rutaEncontrada.startsWith(":/")) {
        QFileInfo info(rutaEncontrada);
        QString suf = info.suffix().isEmpty() ? "mp3" : info.suffix();
        QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
        QString tempRuta = tempDir + "/battleship_sfx_" + tagTemp + "." + suf;

        if (QFile::exists(tempRuta)) {
            QFile::setPermissions(tempRuta, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            QFile::remove(tempRuta);
        }
        if (QFile::copy(rutaEncontrada, tempRuta)) {
            QFile::setPermissions(tempRuta, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            rutaFinal = tempRuta;
        }
    }

    QUrl url = rutaFinal.startsWith(":/") ? QUrl("qrc" + rutaFinal) : QUrl::fromLocalFile(rutaFinal);
    qDebug() << "SFX cargado (" << tagTemp << "):" << url;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    reproductor->setSource(url);
#else
    reproductor->setMedia(url);
#endif
    banderaCargado = true;
}

QString GestorAudio::buscarRutaMusica() const {
    auto esSfx = [](const QString& lower) -> bool {
        return lower.contains("clic") ||
               lower.contains("splash_agua") || lower.endsWith("/agua.wav") || lower.endsWith("/agua.mp3") ||
               lower.contains("explosion_sonido") || lower.endsWith("/impacto.wav") || lower.endsWith("/impacto.mp3") ||
               lower.contains("barco_hundiendose") || lower.endsWith("/hundido.wav") || lower.endsWith("/hundido.mp3") ||
               lower.contains("disparo");
    };

    auto esAudioPuro = [&](const QString& ruta) -> bool {
        QString lower = ruta.toLower();
        if (esSfx(lower)) return false;
        return lower.endsWith(".mp3") || lower.endsWith(".wav") || lower.endsWith(".ogg") ||
               lower.endsWith(".m4a") || lower.endsWith(".aac") || lower.endsWith(".wma") ||
               lower.endsWith(".flac") || lower.endsWith(".opus");
    };

    auto esMusicaPreferida = [&](const QString& ruta) -> bool {
        QString lower = ruta.toLower();
        return esAudioPuro(ruta) && (lower.contains("pirates") || lower.contains("caribbean") || lower.contains("musica"));
    };

    QString respaldo = "";

    QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
    for (int b = 0; b < 2; b++) {
        QDir dir(bases[b]);
        for (int niv = 0; niv < 6; niv++) {
            QString sub[2] = { dir.filePath("sonidos"), dir.filePath("imagenes") };
            for (int s = 0; s < 2; s++) {
                if (QDir(sub[s]).exists()) {
                    QDirIterator it(sub[s], QDir::Files, QDirIterator::Subdirectories);
                    while (it.hasNext()) {
                        QString f = it.next();
                        if (esMusicaPreferida(f)) return f;
                        if (respaldo.isEmpty() && esAudioPuro(f)) respaldo = f;
                    }
                }
            }
            if (!dir.cdUp()) break;
        }
    }

    QDirIterator itQrc(":/", QDirIterator::Subdirectories);
    while (itQrc.hasNext()) {
        QString archivo = itQrc.next();
        if (archivo.startsWith(":/qt-project.org")) continue;
        if (esMusicaPreferida(archivo)) return archivo;
        if (respaldo.isEmpty() && esAudioPuro(archivo)) respaldo = archivo;
    }

    return respaldo;
}

void GestorAudio::iniciarMusica(const QString& ruta) {
    QString rutaObjetivo = ruta;
    if (rutaObjetivo.isEmpty() || !QFile::exists(rutaObjetivo)) {
        rutaObjetivo = buscarRutaMusica();
    }
    if (rutaObjetivo.isEmpty() || !QFile::exists(rutaObjetivo)) {
        return;
    }

    QString rutaReproducible = rutaObjetivo;
    if (rutaObjetivo.startsWith(":/")) {
        QFileInfo info(rutaObjetivo);
        QString ext = info.suffix().isEmpty() ? "mp3" : info.suffix();
        QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
        QString tempRuta = tempDir + "/battleship_pirates_bgm." + ext;

        if (QFile::exists(tempRuta)) {
            QFile::setPermissions(tempRuta, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            QFile::remove(tempRuta);
        }
        if (QFile::copy(rutaObjetivo, tempRuta)) {
            QFile::setPermissions(tempRuta, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
            rutaReproducible = tempRuta;
        }
    }

    QUrl url = rutaReproducible.startsWith(":/") ? QUrl("qrc" + rutaReproducible) : QUrl::fromLocalFile(rutaReproducible);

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

    int volInt = (efectosSilenciados) ? 0 : volumenEfectos;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    float volF = volInt / 100.0f;
    bool mute = (volInt == 0);
    salidaDisparo->setMuted(mute);  salidaDisparo->setVolume(volF);
    salidaAgua->setMuted(mute);     salidaAgua->setVolume(volF);
    salidaImpacto->setMuted(mute);  salidaImpacto->setVolume(volF);
    salidaHundido->setMuted(mute);  salidaHundido->setVolume(volF);
#else
    reproductorDisparo->setVolume(volInt);
    reproductorAgua->setVolume(volInt);
    reproductorImpacto->setVolume(volInt);
    reproductorHundido->setVolume(volInt);
#endif
}

void GestorAudio::reproducirClic() {
    if (!efectosSilenciados && volumenEfectos > 0 && !efectoClic->source().isEmpty()) {
        efectoClic->play();
    }
}

void GestorAudio::reproducirDisparo() {
    if (!efectosSilenciados && volumenEfectos > 0 && disparoCargado) {
        reproductorDisparo->stop();
        reproductorDisparo->setPosition(0);
        reproductorDisparo->play();
    }
}

void GestorAudio::reproducirAgua() {
    if (!efectosSilenciados && volumenEfectos > 0 && aguaCargado) {
        reproductorAgua->stop();
        reproductorAgua->setPosition(0);
        reproductorAgua->play();
    }
}

void GestorAudio::reproducirImpacto() {
    if (!efectosSilenciados && volumenEfectos > 0 && impactoCargado) {
        reproductorImpacto->stop();
        reproductorImpacto->setPosition(0);
        reproductorImpacto->play();
    }
}

void GestorAudio::reproducirHundido() {
    if (!efectosSilenciados && volumenEfectos > 0 && hundidoCargado) {
        reproductorHundido->stop();
        reproductorHundido->setPosition(0);
        reproductorHundido->play();
    }
}

bool GestorAudio::tieneDisparo() const {
    return disparoCargado;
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