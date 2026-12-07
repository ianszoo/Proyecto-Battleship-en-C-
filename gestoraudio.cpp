#include "gestoraudio.h"
#include <QUrl>
#include <QFile>
#include <QDirIterator>

GestorAudio::GestorAudio(QObject* parent)
    : QObject(parent),
    reproductorMusica(new QMediaPlayer(this)),
    reproductorDisparo(new QMediaPlayer(this)),
    reproductorAgua(new QMediaPlayer(this)),
    reproductorImpacto(new QMediaPlayer(this)),
    reproductorHundido(new QMediaPlayer(this)),
    salidaMusica(new QAudioOutput(this)),
    salidaDisparo(new QAudioOutput(this)),
    salidaAgua(new QAudioOutput(this)),
    salidaImpacto(new QAudioOutput(this)),
    salidaHundido(new QAudioOutput(this)),
    efectoClic(new QSoundEffect(this)),
    volumenMusica(70),
    volumenEfectos(80),
    musicaSilenciada(false),
    efectosSilenciados(false),
    musicaCargada(false),
    disparoCargado(false),
    aguaCargado(false),
    impactoCargado(false),
    hundidoCargado(false){

    reproductorMusica->setAudioOutput(salidaMusica);
    reproductorMusica->setLoops(QMediaPlayer::Infinite);
    reproductorDisparo->setAudioOutput(salidaDisparo);
    reproductorAgua->setAudioOutput(salidaAgua);
    reproductorImpacto->setAudioOutput(salidaImpacto);
    reproductorHundido->setAudioOutput(salidaHundido);

    cargarClic();
    cargarEfectoMedia(reproductorDisparo,disparoCargado,"disparo","disparo_sonido");
    cargarEfectoMedia(reproductorAgua,aguaCargado,"splash_agua_sonido","agua");
    cargarEfectoMedia(reproductorImpacto,impactoCargado,"explosion_sonido","impacto");
    cargarEfectoMedia(reproductorHundido,hundidoCargado,"barco_hundiendose_sonido","hundido");

    aplicarVolumenMusica();
    aplicarVolumenEfectos();
}

GestorAudio::~GestorAudio(){
    reproductorMusica->stop();
    reproductorDisparo->stop();
    reproductorAgua->stop();
    reproductorImpacto->stop();
    reproductorHundido->stop();
}

void GestorAudio::cargarClic(){
    const char* rutas[]={
        ":/new/prefix1/sonidos/clic.wav",
        ":/new/prefix1/imagenes/clic.wav",
        ":/new/prefix1/clic.wav"
    };
    for(int i=0; i<3; i++){
        if(QFile::exists(rutas[i])){
            efectoClic->setSource(QUrl(QString("qrc")+rutas[i]));
            return;
        }
    }
}

void GestorAudio::cargarEfectoMedia(QMediaPlayer* player, bool& cargado, const char* nombre1, const char* nombre2){
    const char* ext[]={".mp3",".wav",".ogg",".m4a"};
    const char* carpetas[]={":/new/prefix1/sonidos/",":/new/prefix1/imagenes/",":/new/prefix1/"};
    const char* nombres[]={nombre1,nombre2};

    for(int n=0; n<2; n++){
        if(nombres[n]==nullptr) continue;
        for(int c=0; c<3; c++){
            for(int e=0; e<4; e++){
                QString ruta=QString(carpetas[c])+nombres[n]+ext[e];
                if(QFile::exists(ruta)){
                    player->setSource(QUrl("qrc"+ruta));
                    cargado=true;
                    return;
                }
            }
        }
    }
}

QString GestorAudio::buscarMusicaEnRecursos() const{
    QDirIterator it(":/new/prefix1",QDirIterator::Subdirectories);
    while(it.hasNext()){
        QString archivo=it.next();
        QString lower=archivo.toLower();

        if(lower.contains("clic") || lower.contains("disparo") || lower.contains("agua") ||
            lower.contains("explosion") || lower.contains("impacto") || lower.contains("hundido")){
            continue;
        }
        if(lower.endsWith(".mp3") || lower.endsWith(".wav") || lower.endsWith(".ogg") || lower.endsWith(".mp4")){
            return archivo;
        }
    }
    return "";
}

void GestorAudio::iniciarMusica(const QString& ruta){
    QString rutaObjetivo=ruta;
    if(rutaObjetivo.isEmpty() || !QFile::exists(rutaObjetivo)){
        rutaObjetivo=buscarMusicaEnRecursos();
    }
    if(rutaObjetivo.isEmpty() || !QFile::exists(rutaObjetivo)){
        return;
    }

    reproductorMusica->setSource(QUrl("qrc"+rutaObjetivo));
    musicaCargada=true;
    aplicarVolumenMusica();
}

void GestorAudio::iniciarMusicaPirates(){
    iniciarMusica("");
}

void GestorAudio::aplicarVolumenMusica(){
    int volEfectivo=musicaSilenciada ? 0:volumenMusica;
    salidaMusica->setMuted(volEfectivo==0);
    salidaMusica->setVolume(volEfectivo/100.0f);

    if(musicaCargada){
        if(volEfectivo==0) reproductorMusica->pause();
        else reproductorMusica->play();
    }
}

void GestorAudio::aplicarVolumenEfectos(){
    double volD=efectosSilenciados ? 0.0:(volumenEfectos/100.0);
    efectoClic->setVolume(volD);

    float volF=efectosSilenciados ? 0.0f:(volumenEfectos/100.0f);
    bool mute=(efectosSilenciados || volumenEfectos==0);
    salidaDisparo->setMuted(mute); salidaDisparo->setVolume(volF);
    salidaAgua->setMuted(mute);    salidaAgua->setVolume(volF);
    salidaImpacto->setMuted(mute); salidaImpacto->setVolume(volF);
    salidaHundido->setMuted(mute); salidaHundido->setVolume(volF);
}

void GestorAudio::reproducirEfecto(QMediaPlayer* player, bool cargado){
    if(!efectosSilenciados && volumenEfectos>0 && cargado){
        player->stop();
        player->setPosition(0);
        player->play();
    }
}

void GestorAudio::reproducirClic(){
    if(!efectosSilenciados && volumenEfectos>0 && !efectoClic->source().isEmpty()){
        efectoClic->play();
    }
}

void GestorAudio::reproducirDisparo(){
    reproducirEfecto(reproductorDisparo,disparoCargado);
}
void GestorAudio::reproducirAgua(){
    reproducirEfecto(reproductorAgua,aguaCargado);
}
void GestorAudio::reproducirImpacto(){
    reproducirEfecto(reproductorImpacto,impactoCargado);
}
void GestorAudio::reproducirHundido(){
    reproducirEfecto(reproductorHundido,hundidoCargado);
}
bool GestorAudio::tieneDisparo() const{
    return disparoCargado;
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
    if(!musicaSilenciada && volumenMusica==0) volumenMusica=50;
    aplicarVolumenMusica();
}

void GestorAudio::alternarMuteEfectos(){
    efectosSilenciados=!efectosSilenciados;
    if(!efectosSilenciados && volumenEfectos==0) volumenEfectos=50;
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