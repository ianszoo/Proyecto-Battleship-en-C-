#include "ventanabase.h"

VentanaBase::VentanaBase(QWidget* parent)
    : QMainWindow(parent),
    audio(nullptr),
    popupSonido(nullptr),
    rectBocina(0.913,0.023,0.074,0.132),
    bocinaActiva(false),
    hoverBocina(false){

    setMinimumSize(1024,576);
    setMouseTracking(true);
}

VentanaBase::~VentanaBase(){
}

void VentanaBase::onVolumenCambiado(){
    update();
}

void VentanaBase::actualizarFondoEscalado(){
    if(!imgFondo.isNull() && width()>0 && height()>0){
        imgFondoEscalado=imgFondo.scaled(size(),Qt::IgnoreAspectRatio,Qt::SmoothTransformation);
    }else{
        imgFondoEscalado=QPixmap();
    }
}

void VentanaBase::inicializarAudioYPopup(GestorAudio* audioExterno, bool activarBocina){
    bocinaActiva=activarBocina;

    if(audioExterno!=nullptr){
        audio=audioExterno;
    }else{
        audio=new GestorAudio(this);
        audio->iniciarMusicaPirates();
    }

    imgMute=PopupSonido::quitarFondoVerde(PopupSonido::cargarImagen("sonido_mute"),true);
    popupSonido=new PopupSonido(audio,this);
    connect(popupSonido,&PopupSonido::volumenCambiado,this,&VentanaBase::onVolumenCambiado);
    actualizarFondoEscalado();
}

QRect VentanaBase::obtenerRectAbsoluto(const QRectF& rel) const{
    return QRect(static_cast<int>(rel.x()*width()),
                 static_cast<int>(rel.y()*height()),
                 static_cast<int>(rel.width()*width()),
                 static_cast<int>(rel.height()*height()));
}

void VentanaBase::dibujarResaltado(QPainter& painter, const QRect& r, int radio) const{
    painter.setPen(QPen(QColor(255,225,90,210),3));
    painter.setBrush(QColor(255,220,90,35));
    painter.drawRoundedRect(r,radio,radio);
}

void VentanaBase::dibujarContenido(QPainter& painter){
    Q_UNUSED(painter);
}

void VentanaBase::alRedimensionar(){
}

void VentanaBase::alMoverMouse(const QPoint& pos){
    Q_UNUSED(pos);
}

void VentanaBase::alHacerClic(const QPoint& pos){
    Q_UNUSED(pos);
}

void VentanaBase::alPresionarEscape(){
    close();
}

void VentanaBase::paintEvent(QPaintEvent* event){
    Q_UNUSED(event);
    QPainter painter(this);

    if(!imgFondoEscalado.isNull()){
        painter.drawPixmap(0,0,imgFondoEscalado);
    }else{
        painter.fillRect(rect(),QColor(11,25,44));
    }

    dibujarContenido(painter);

    if(bocinaActiva && audio!=nullptr && audio->estaAudioGeneralSilenciado() && !imgMute.isNull()){
        painter.drawPixmap(obtenerRectAbsoluto(rectBocina),imgMute);
    }

    if(bocinaActiva && hoverBocina && popupSonido!=nullptr && !popupSonido->isVisible()){
        dibujarResaltado(painter,obtenerRectAbsoluto(rectBocina),6);
    }
}

void VentanaBase::resizeEvent(QResizeEvent* event){
    QMainWindow::resizeEvent(event);
    actualizarFondoEscalado();
    if(popupSonido!=nullptr){
        popupSonido->setGeometry(0,0,width(),height());
    }
    alRedimensionar();
}

void VentanaBase::mouseMoveEvent(QMouseEvent* event){
    if(popupSonido!=nullptr && popupSonido->isVisible()){
        unsetCursor();
        return;
    }

    QPoint pos=event->pos();
    if(bocinaActiva && obtenerRectAbsoluto(rectBocina).contains(pos)){
        setCursor(Qt::PointingHandCursor);
        if(!hoverBocina){
            hoverBocina=true;
            update();
        }
        return;
    }

    if(hoverBocina){
        hoverBocina=false;
        update();
    }

    alMoverMouse(pos);
}

void VentanaBase::mousePressEvent(QMouseEvent* event){
    if(event->button()!=Qt::LeftButton){
        return;
    }
    if(popupSonido!=nullptr && popupSonido->isVisible()){
        return;
    }

    QPoint pos=event->pos();
    if(bocinaActiva && obtenerRectAbsoluto(rectBocina).contains(pos)){
        if(audio!=nullptr){
            audio->reproducirClic();
        }
        if(popupSonido!=nullptr){
            popupSonido->abrir();
        }
        return;
    }

    alHacerClic(pos);
}

void VentanaBase::keyPressEvent(QKeyEvent* event){
    if(event->key()==Qt::Key_Escape){
        if(popupSonido!=nullptr && popupSonido->isVisible()){
            popupSonido->hide();
        }else{
            alPresionarEscape();
        }
        return;
    }
    QMainWindow::keyPressEvent(event);
}