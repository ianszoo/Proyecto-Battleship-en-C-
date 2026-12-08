#include "popupextras.h"
#include "popupsonido.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPainter>
#include <QFont>

PopupInstrucciones::PopupInstrucciones(GestorAudio* audio, QWidget* parent)
    : QWidget(parent),
    audio(audio),
    paginaActual(1){

    setObjectName("overlayInstrucciones");
    if(parent!=nullptr){
        setGeometry(0,0,parent->width(),parent->height());
    }else{
        setFixedSize(1024,576);
    }
    setStyleSheet("#overlayInstrucciones{ background-color: rgba(0, 0, 0, 185); }");

    QVBoxLayout* layoutFondo=new QVBoxLayout(this);
    layoutFondo->setAlignment(Qt::AlignCenter);

    panel=new QWidget(this);
    panel->setFixedSize(760,620);
    panel->setStyleSheet("background-color: #2b1709; border: 4px solid #e5a93c; border-radius: 12px;");

    QVBoxLayout* layout=new QVBoxLayout(panel);
    layout->setContentsMargins(16,14,16,14);
    layout->setSpacing(10);

    lblImagen=new QLabel(panel);
    lblImagen->setAlignment(Qt::AlignCenter);
    lblImagen->setFixedSize(720,520);
    lblImagen->setStyleSheet("background-color: #160c05; border: 2px solid #9e6a26; border-radius: 8px;");

    QHBoxLayout* barraBotones=new QHBoxLayout();
    QString estiloBtn="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; "
                        "border: 2px solid #f4c552; border-radius: 6px; padding: 7px 16px; font-size: 13px; }"
                        "QPushButton:disabled{ background-color: #3d2412; color: #8c7b6b; border-color: #6b5340; }";

    btnAnterior=new QPushButton("< Anterior",panel);
    btnSiguiente=new QPushButton("Siguiente >",panel);
    btnCerrar=new QPushButton("VOLVER",panel);
    btnAnterior->setStyleSheet(estiloBtn);
    btnSiguiente->setStyleSheet(estiloBtn);
    btnCerrar->setStyleSheet(estiloBtn);

    lblPagina=new QLabel("Pagina 1 / 4",panel);
    lblPagina->setAlignment(Qt::AlignCenter);
    lblPagina->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 14px; border: none;");

    barraBotones->addWidget(btnAnterior);
    barraBotones->addStretch();
    barraBotones->addWidget(lblPagina);
    barraBotones->addStretch();
    barraBotones->addWidget(btnSiguiente);
    barraBotones->addSpacing(12);
    barraBotones->addWidget(btnCerrar);

    layout->addWidget(lblImagen,0,Qt::AlignCenter);
    layout->addLayout(barraBotones);
    layoutFondo->addWidget(panel);

    connect(btnAnterior,&QPushButton::clicked,this,&PopupInstrucciones::irAnterior);
    connect(btnSiguiente,&QPushButton::clicked,this,&PopupInstrucciones::irSiguiente);
    connect(btnCerrar,&QPushButton::clicked,this,&PopupInstrucciones::cerrarPopup);

    hide();
}

void PopupInstrucciones::actualizarVista(){
    QString nombreImg=QString("instrucciones%1").arg(paginaActual);
    QPixmap pix=PopupSonido::cargarImagen(nombreImg);

    if(!pix.isNull()){
        lblImagen->setPixmap(pix.scaled(lblImagen->size(),Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }else{
        lblImagen->setText(QString("Coloca %1.png en imagenes/ y recursos.qrc").arg(nombreImg));
        lblImagen->setStyleSheet("color: #fff2cc; font-size: 15px; background-color: #160c05; border: 2px solid #9e6a26;");
    }

    lblPagina->setText(QString("Pagina %1 / 4").arg(paginaActual));
    btnAnterior->setEnabled(paginaActual>1);
    btnSiguiente->setEnabled(paginaActual<4);
}

void PopupInstrucciones::irAnterior(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    if(paginaActual>1){
        paginaActual--;
        actualizarVista();
    }
}

void PopupInstrucciones::irSiguiente(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    if(paginaActual<4){
        paginaActual++;
        actualizarVista();
    }
}

void PopupInstrucciones::cerrarPopup(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    hide();
    emit cerrado();
}

void PopupInstrucciones::keyPressEvent(QKeyEvent* event){
    if(event->key()==Qt::Key_Left){
        irAnterior();
        return;
    }
    if(event->key()==Qt::Key_Right){
        irSiguiente();
        return;
    }
    if(event->key()==Qt::Key_Escape){
        cerrarPopup();
        return;
    }
    QWidget::keyPressEvent(event);
}

void PopupInstrucciones::abrir(){
    if(parentWidget()!=nullptr){
        setGeometry(0,0,parentWidget()->width(),parentWidget()->height());
    }
    paginaActual=1;
    actualizarVista();
    raise();
    show();
    setFocus();
}

static const char* NOMBRES_TROFEOS[4]={
    "Brujula de Oro",
    "Catalejo Real",
    "Cofre del Kraken",
    "Corona de los Mares"
};
static const int COSTOS_TROFEOS[4]={150,300,500,850};

QPixmap PopupTrofeos::obtenerSpriteDoblones(int tamPx){
    QPixmap ext=PopupSonido::cargarImagen("doblones");
    if(!ext.isNull()){
        return PopupSonido::limpiarFondoSprite(ext).scaled(tamPx,tamPx,Qt::KeepAspectRatio,Qt::SmoothTransformation);
    }

    QPixmap pix(tamPx,tamPx);
    pix.fill(Qt::transparent);
    QPainter p(&pix);
    p.setRenderHint(QPainter::Antialiasing,true);
    p.setPen(QPen(QColor(150,95,15),2));
    p.setBrush(QColor(245,195,45));
    p.drawEllipse(3,3,tamPx-6,tamPx-6);
    p.setPen(QPen(QColor(255,240,150),2));
    p.setBrush(QColor(218,160,25));
    p.drawEllipse(8,8,tamPx-16,tamPx-16);
    p.setPen(QColor(110,65,10));
    p.setFont(QFont("Arial",tamPx/3,QFont::Bold));
    p.drawText(pix.rect(),Qt::AlignCenter,"$");
    return pix;
}

PopupTrofeos::PopupTrofeos(GestorAudio* audio, GestorCuentas* cuentas, QWidget* parent)
    : QWidget(parent),
    audio(audio),
    cuentas(cuentas){

    setObjectName("overlayTrofeos");
    if(parent!=nullptr){
        setGeometry(0,0,parent->width(),parent->height());
    }else{
        setFixedSize(1024,576);
    }
    setStyleSheet("#overlayTrofeos{ background-color: rgba(0, 0, 0, 185); }");

    QVBoxLayout* layoutFondo=new QVBoxLayout(this);
    layoutFondo->setAlignment(Qt::AlignCenter);

    panel=new QWidget(this);
    panel->setFixedSize(680,580);
    panel->setStyleSheet("background-color: #2b1709; border: 4px solid #e5a93c; border-radius: 12px;");

    QVBoxLayout* layout=new QVBoxLayout(panel);
    layout->setContentsMargins(20,16,20,16);
    layout->setSpacing(10);

    QLabel* lblTitulo=new QLabel("SALA DE TROFEOS Y COFRES",panel);
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 20px; border: none;");

    QHBoxLayout* barraSuperior=new QHBoxLayout();
    barraSuperior->setSpacing(14);

    QWidget* cajaMoneda=new QWidget(panel);
    cajaMoneda->setFixedSize(140,86);
    cajaMoneda->setStyleSheet("background-color: #1a0d05; border: 2px solid #f4c552; border-radius: 8px;");
    QVBoxLayout* layMoneda=new QVBoxLayout(cajaMoneda);
    layMoneda->setContentsMargins(6,4,6,4);
    layMoneda->setSpacing(2);
    layMoneda->setAlignment(Qt::AlignCenter);

    lblMonedaImg=new QLabel(cajaMoneda);
    lblMonedaImg->setFixedSize(48,48);
    lblMonedaImg->setAlignment(Qt::AlignCenter);
    lblMonedaImg->setStyleSheet("border: none; background: transparent;");
    lblMonedaImg->setPixmap(obtenerSpriteDoblones(46));

    lblMonedaCantidad=new QLabel("0 Doblones",cajaMoneda);
    lblMonedaCantidad->setAlignment(Qt::AlignCenter);
    lblMonedaCantidad->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 13px; border: none; background: transparent;");

    layMoneda->addWidget(lblMonedaImg,0,Qt::AlignCenter);
    layMoneda->addWidget(lblMonedaCantidad);

    lblResumen=new QLabel(panel);
    lblResumen->setAlignment(Qt::AlignCenter);
    lblResumen->setStyleSheet("background-color: #1a0d05; color: #fff2cc; font-weight: bold; font-size: 14px; "
                              "border: 2px solid #9e6a26; border-radius: 8px; padding: 8px;");

    barraSuperior->addWidget(cajaMoneda);
    barraSuperior->addWidget(lblResumen,1);

    QGridLayout* grid=new QGridLayout();
    grid->setSpacing(12);

    QString estiloBtn="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; "
                        "border: 2px solid #f4c552; border-radius: 6px; padding: 6px 10px; font-size: 12px; }"
                        "QPushButton:disabled{ background-color: #3d2412; color: #a89985; border-color: #6b5340; }";

    for(int i=0; i<4; i++){
        QWidget* tarjeta=new QWidget(panel);
        tarjeta->setStyleSheet("background-color: #3b200d; border: 2px solid #c98c32; border-radius: 8px;");
        QVBoxLayout* layT=new QVBoxLayout(tarjeta);
        layT->setAlignment(Qt::AlignCenter);
        layT->setSpacing(6);

        lblIconos[i]=new QLabel(tarjeta);
        lblIconos[i]->setFixedSize(96,96);
        lblIconos[i]->setAlignment(Qt::AlignCenter);
        lblIconos[i]->setStyleSheet("border: none; background: transparent;");

        QPixmap img=PopupSonido::limpiarFondoSprite(PopupSonido::cargarImagen(QString("trofeo%1").arg(i+1)));
        if(!img.isNull()){
            lblIconos[i]->setPixmap(img.scaled(90,90,Qt::KeepAspectRatio,Qt::FastTransformation));
        }else{
            lblIconos[i]->setText("TROFEO");
        }

        lblNombres[i]=new QLabel(NOMBRES_TROFEOS[i],tarjeta);
        lblNombres[i]->setAlignment(Qt::AlignCenter);
        lblNombres[i]->setStyleSheet("color: #ffd86b; font-weight: bold; font-size: 13px; border: none;");

        btnComprar[i]=new QPushButton(tarjeta);
        btnComprar[i]->setStyleSheet(estiloBtn);

        layT->addWidget(lblIconos[i],0,Qt::AlignCenter);
        layT->addWidget(lblNombres[i]);
        layT->addWidget(btnComprar[i]);

        grid->addWidget(tarjeta,i/2,i%2);

        connect(btnComprar[i],&QPushButton::clicked,this,&PopupTrofeos::onBotonComprarClick);
    }

    lblEstadoCompra=new QLabel("Gana batallas y Estrellas para conseguir Doblones y comprar trofeos.",panel);
    lblEstadoCompra->setAlignment(Qt::AlignCenter);
    lblEstadoCompra->setStyleSheet("color: #7ee8ff; font-size: 12px; font-weight: bold; border: none;");

    btnCerrar=new QPushButton("LISTO",panel);
    btnCerrar->setFixedWidth(140);
    btnCerrar->setStyleSheet(estiloBtn);

    layout->addWidget(lblTitulo);
    layout->addLayout(barraSuperior);
    layout->addLayout(grid);
    layout->addWidget(lblEstadoCompra);
    layout->addWidget(btnCerrar,0,Qt::AlignCenter);
    layoutFondo->addWidget(panel);

    connect(btnCerrar,&QPushButton::clicked,this,&PopupTrofeos::cerrarPopup);
    hide();
}

void PopupTrofeos::actualizarVista(){
    if(cuentas==nullptr || !cuentas->haySesionActiva()){
        return;
    }

    int saldo=cuentas->getDoblones();
    lblMonedaCantidad->setText(QString("%1 Doblones").arg(saldo));
    lblResumen->setText(QString("Estrellas totales: ★ %1 / 9\nTrofeos comprados: %2 / 4")
                            .arg(cuentas->getTotalEstrellas())
                            .arg(cuentas->getCantidadTrofeos()));

    for(int i=0; i<4; i++){
        bool yaTiene=cuentas->tieneTrofeo(i);
        if(yaTiene){
            btnComprar[i]->setText("OBTENIDO ✓");
            btnComprar[i]->setEnabled(false);
            btnComprar[i]->setStyleSheet("QPushButton{ background-color: #1f5c2e; color: #a8ffbe; font-weight: bold; "
                                         "border: 2px solid #4be374; border-radius: 6px; padding: 6px 10px; font-size: 12px; }");
        }else{
            btnComprar[i]->setText(QString("Comprar (%1 Doblones)").arg(COSTOS_TROFEOS[i]));
            btnComprar[i]->setEnabled(saldo>=COSTOS_TROFEOS[i]);
            btnComprar[i]->setStyleSheet("QPushButton{ background-color: #b86f28; color: white; font-weight: bold; "
                                         "border: 2px solid #f4c552; border-radius: 6px; padding: 6px 10px; font-size: 12px; }"
                                         "QPushButton:disabled{ background-color: #3d2412; color: #8c7b6b; border-color: #6b5340; }");
        }
    }
}

void PopupTrofeos::intentarComprar(int idTrofeo, int costo){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    if(cuentas!=nullptr && cuentas->comprarTrofeo(idTrofeo,costo)){
        lblEstadoCompra->setText(QString("¡Desbloqueaste el trofeo: %1!").arg(NOMBRES_TROFEOS[idTrofeo]));
        actualizarVista();
        emit trofeoComprado();
    }
}

void PopupTrofeos::cerrarPopup(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    hide();
}

void PopupTrofeos::onBotonComprarClick(){
    QObject* emisor=sender();
    for(int i=0; i<4; i++){
        if(emisor==btnComprar[i]){
            intentarComprar(i,COSTOS_TROFEOS[i]);
            break;
        }
    }
}

void PopupTrofeos::abrir(){
    if(parentWidget()!=nullptr){
        setGeometry(0,0,parentWidget()->width(),parentWidget()->height());
    }
    lblEstadoCompra->setText("Gana batallas y Estrellas para conseguir Doblones y comprar trofeos.");
    lblMonedaImg->setPixmap(obtenerSpriteDoblones(46));
    actualizarVista();
    raise();
    show();
}