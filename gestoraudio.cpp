#include "gestoraudio.h"
#include <QUrl>
#include <QFile>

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
    musicaCargada(false){

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    salidaMusica=new QAudioOutput(this);
    reproductorMusica->setAudioOutput(salidaMusica);
    reproductorMusica->setLoops(QMediaPlayer::Infinite);
#else
    connect(reproductorMusica,&QMediaPlayer::mediaStatusChanged,this,[this](QMediaPlayer::MediaStatus estado){
        if(estado==QMediaPlayer::EndOfMedia && !musicaSilenciada && volumenMusica>0){
            reproductorMusica->play();
        }
    });
#endif

    cargarEfecto(efectoClic,":/new/prefix1/sonidos/clic.wav");
    cargarEfecto(efectoAgua,":/new/prefix1/sonidos/agua.wav");
    cargarEfecto(efectoImpacto,":/new/prefix1/sonidos/impacto.wav");

    aplicarVolumenMusica();
    aplicarVolumenEfectos();
}

GestorAudio::~GestorAudio(){
    reproductorMusica->stop();
}

void GestorAudio::cargarEfecto(QSoundEffect* efecto, const QString& ruta){
    if(QFile::exists(ruta)){
        QString urlTexto=ruta.startsWith(":/") ? ("qrc"+ruta):ruta;
        efecto->setSource(QUrl(urlTexto));
    }
}

void GestorAudio::iniciarMusica(const QString& ruta){
    if(!QFile::exists(ruta)){
        return;
    }
    QString urlTexto=ruta.startsWith(":/") ? ("qrc"+ruta):ruta;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    reproductorMusica->setSource(QUrl(urlTexto));
#else
    reproductorMusica->setMedia(QUrl(urlTexto));
#endif
    musicaCargada=true;
    aplicarVolumenMusica();
}

void GestorAudio::aplicarVolumenMusica(){
    int volEfectivo=(musicaSilenciada) ? 0:volumenMusica;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    salidaMusica->setVolume(volEfectivo/100.0f);
#else
    reproductorMusica->setVolume(volEfectivo);
#endif
    if(musicaCargada){
        if(volEfectivo==0){
            reproductorMusica->pause();
        }else{
            reproductorMusica->play();
        }
    }
}

void GestorAudio::aplicarVolumenEfectos(){
    double volEfectivo=(efectosSilenciados) ? 0.0:(volumenEfectos/100.0);
    efectoClic->setVolume(volEfectivo);
    efectoAgua->setVolume(volEfectivo);
    efectoImpacto->setVolume(volEfectivo);
}

void GestorAudio::reproducirClic(){
    if(!efectosSilenciados && volumenEfectos>0 && !efectoClic->source().isEmpty()){
        efectoClic->play();
    }
}

void GestorAudio::reproducirAgua(){
    if(!efectosSilenciados && volumenEfectos>0 && !efectoAgua->source().isEmpty()){
        efectoAgua->play();
    }
}

void GestorAudio::reproducirImpacto(){
    if(!efectosSilenciados && volumenEfectos>0 && !efectoImpacto->source().isEmpty()){
        efectoImpacto->play();
    }
}

void GestorAudio::setVolumenMusica(int valor){
    if(valor<0) valor=0;
    if(valor>100) valor=100;
    volumenMusica=valor;
    musicaSilenciada=(volumenMusica==0);
    aplicarVolumenMusica();
}

void GestorAudio::setVolumenEfectos(int valor){
    if(valor<0) valor=0;
    if(valor>100) valor=100;
    volumenEfectos=valor;
    efectosSilenciados=(volumenEfectos==0);
    aplicarVolumenEfectos();
}

void GestorAudio::alternarMuteMusica(){
    musicaSilenciada=!musicaSilenciada;
    if(!musicaSilenciada && volumenMusica==0){
        volumenMusica=50;
    }
    aplicarVolumenMusica();
}

void GestorAudio::alternarMuteEfectos(){
    efectosSilenciados=!efectosSilenciados;
    if(!efectosSilenciados && volumenEfectos==0){
        volumenEfectos=50;
    }
    aplicarVolumenEfectos();
}

int GestorAudio::getVolumenMusica() const{
    return volumenMusica;
}

int GestorAudio::getVolumenEfectos() const{
    return volumenEfectos;
}

bool GestorAudio::estaMusicaSilenciada() const{
    return musicaSilenciada || volumenMusica==0;
}

bool GestorAudio::estanEfectosSilenciados() const{
    return efectosSilenciados || volumenEfectos==0;
}

bool GestorAudio::estaAudioGeneralSilenciado() const{
    return estaMusicaSilenciada() && estanEfectosSilenciados();
}