#include "popupsonido.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QFile>

PopupSonido::PopupSonido(GestorAudio* audio, QWidget* parent)
    : QWidget(parent),
    audio(audio){

    setObjectName("overlaySonido");
    if(parent!=nullptr){
        setGeometry(0,0,parent->width(),parent->height());
    }else{
        setFixedSize(1024,576);
    }
    setStyleSheet("#overlaySonido{ background-color: rgba(0, 0, 0, 165); }");

    imgPopupSonido=quitarFondoVerde(cargarImagen("popup_sonido"),true);

    QVBoxLayout* layoutFondo=new QVBoxLayout(this);
    layoutFondo->setAlignment(Qt::AlignCenter);

    panelSonido=new QLabel(this);
    panelSonido->setFixedSize(560,360);
    panelSonido->setScaledContents(true);

    if(!imgPopupSonido.isNull()){
        panelSonido->setPixmap(imgPopupSonido);
        panelSonido->setStyleSheet("background: transparent;");
    }else{
        panelSonido->setStyleSheet("background-color: #5c3317; border: 4px solid #e5a93c; border-radius: 10px;");
    }

    QVBoxLayout* layoutControles=new QVBoxLayout(panelSonido);
    layoutControles->setContentsMargins(75,92,75,38);
    layoutControles->setSpacing(10);

    QString estiloTexto="color: #fff2cc; font-weight: bold; font-size: 16px; background: transparent;";
    QString estiloBoton="QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 6px 12px; }";
    QString estiloSlider="QSlider::groove:horizontal{ height: 10px; background: #2b1709; border: 1px solid #f4c552; border-radius: 5px; }"
                           "QSlider::sub-page:horizontal{ background: #e5a93c; border-radius: 5px; }"
                           "QSlider::handle:horizontal{ background: #ffd86b; border: 2px solid #5c3317; width: 20px; margin: -6px 0; border-radius: 10px; }";

    QHBoxLayout* filaMusica=new QHBoxLayout();
    lblMusica=new QLabel(panelSonido);
    lblMusica->setStyleSheet(estiloTexto);
    btnMuteMusica=new QPushButton(panelSonido);
    btnMuteMusica->setStyleSheet(estiloBoton);
    filaMusica->addWidget(lblMusica);
    filaMusica->addStretch();
    filaMusica->addWidget(btnMuteMusica);

    sliderMusica=new QSlider(Qt::Horizontal,panelSonido);
    sliderMusica->setRange(0,100);
    sliderMusica->setStyleSheet(estiloSlider);

    QHBoxLayout* filaEfectos=new QHBoxLayout();
    lblEfectos=new QLabel(panelSonido);
    lblEfectos->setStyleSheet(estiloTexto);
    btnMuteEfectos=new QPushButton(panelSonido);
    btnMuteEfectos->setStyleSheet(estiloBoton);
    filaEfectos->addWidget(lblEfectos);
    filaEfectos->addStretch();
    filaEfectos->addWidget(btnMuteEfectos);

    sliderEfectos=new QSlider(Qt::Horizontal,panelSonido);
    sliderEfectos->setRange(0,100);
    sliderEfectos->setStyleSheet(estiloSlider);

    btnCerrarSonido=new QPushButton("LISTO",panelSonido);
    btnCerrarSonido->setStyleSheet(estiloBoton);
    btnCerrarSonido->setFixedWidth(140);

    layoutControles->addLayout(filaMusica);
    layoutControles->addWidget(sliderMusica);
    layoutControles->addSpacing(8);
    layoutControles->addLayout(filaEfectos);
    layoutControles->addWidget(sliderEfectos);
    layoutControles->addStretch();
    layoutControles->addWidget(btnCerrarSonido,0,Qt::AlignCenter);

    layoutFondo->addWidget(panelSonido);

    connect(sliderMusica,&QSlider::valueChanged,this,&PopupSonido::onSliderMusica);
    connect(sliderEfectos,&QSlider::valueChanged,this,&PopupSonido::onSliderEfectos);
    connect(btnMuteMusica,&QPushButton::clicked,this,&PopupSonido::onMuteMusica);
    connect(btnMuteEfectos,&QPushButton::clicked,this,&PopupSonido::onMuteEfectos);
    connect(btnCerrarSonido,&QPushButton::clicked,this,&PopupSonido::onCerrar);

    actualizarControles();
    hide();
}

void PopupSonido::onSliderMusica(int valor){
    if(audio!=nullptr){
        audio->setVolumenMusica(valor);
    }
    actualizarControles();
    emit volumenCambiado();
}

void PopupSonido::onSliderEfectos(int valor){
    if(audio!=nullptr){
        audio->setVolumenEfectos(valor);
    }
    actualizarControles();
    emit volumenCambiado();
}

void PopupSonido::onMuteMusica(){
    if(audio!=nullptr){
        audio->reproducirClic();
        audio->alternarMuteMusica();
    }
    actualizarControles();
    emit volumenCambiado();
}

void PopupSonido::onMuteEfectos(){
    if(audio!=nullptr){
        audio->alternarMuteEfectos();
        audio->reproducirClic();
    }
    actualizarControles();
    emit volumenCambiado();
}

void PopupSonido::onCerrar(){
    if(audio!=nullptr){
        audio->reproducirClic();
    }
    hide();
}

QPixmap PopupSonido::cargarImagen(const QString& nombreBase){
    const char* ext[]={".png",".jpg",".jpeg",""};
    const char* prefijos[]={":/new/prefix1/imagenes/",":/new/prefix1/","imagenes/"};

    QString alt=nombreBase;
    if(!alt.isEmpty()){
        alt[0]=alt[0].toUpper();
    }
    QString variantes[2]={nombreBase,alt};

    for(int v=0; v<2; v++){
        if(v==1 && variantes[1]==variantes[0]){
            continue;
        }
        for(int p=0; p<3; p++){
            for(int e=0; e<4; e++){
                QString ruta=QString(prefijos[p])+variantes[v]+ext[e];
                if(QFile::exists(ruta)){
                    QPixmap pix(ruta);
                    if(!pix.isNull()){
                        return pix;
                    }
                }
            }
        }
    }
    return QPixmap();
}

QPixmap PopupSonido::quitarFondoVerde(const QPixmap& origen, bool recortar){
    if(origen.isNull()){
        return origen;
    }

    QImage img=origen.toImage().convertToFormat(QImage::Format_ARGB32);
    if(img.width()>600 || img.height()>600){
        img=img.scaled(600,600,Qt::KeepAspectRatio,Qt::FastTransformation);
    }

    int minX=img.width(), minY=img.height(), maxX=-1, maxY=-1;

    for(int y=0; y<img.height(); y++){
        for(int x=0; x<img.width(); x++){
            QRgb px=img.pixel(x,y);
            int r=qRed(px), g=qGreen(px), b=qBlue(px);
            if(g>r+18 && g>b+18){
                img.setPixel(x,y,qRgba(0,0,0,0));
            }else{
                if(x<minX) minX=x;
                if(y<minY) minY=y;
                if(x>maxX) maxX=x;
                if(y>maxY) maxY=y;
            }
        }
    }

    if(recortar && minX<=maxX && minY<=maxY){
        img=img.copy(minX,minY,maxX-minX+1,maxY-minY+1);
    }
    return QPixmap::fromImage(img);
}

bool PopupSonido::esPixelFondo(QRgb px){
    if(qAlpha(px)<=10){
        return true;
    }
    int r=qRed(px), g=qGreen(px), b=qBlue(px);
    int maxC=qMax(r,qMax(g,b));
    int minC=qMin(r,qMin(g,b));
    bool esGrisOBlanco=(minC>=165 && (maxC-minC)<=32);
    bool esVerde=(g>r+18 && g>b+18);
    return esGrisOBlanco || esVerde;
}

QPixmap PopupSonido::limpiarFondoSprite(const QPixmap& origen){
    if(origen.isNull()){
        return origen;
    }

    QImage img=origen.toImage().convertToFormat(QImage::Format_ARGB32);
    if(img.width()>260 || img.height()>260){
        img=img.scaled(260,260,Qt::KeepAspectRatio,Qt::FastTransformation);
    }

    int w=img.width(), h=img.height();
    int total=w*h;
    if(total<=0){
        return origen;
    }

    if(qAlpha(img.pixel(0,0))<=10 && qAlpha(img.pixel(w-1,0))<=10){
        return QPixmap::fromImage(img);
    }

    bool* visitado=new bool[total];
    PuntoFondo* cola=new PuntoFondo[total];
    for(int i=0; i<total; i++){
        visitado[i]=false;
    }

    int frente=0, final=0;

    for(int x=0; x<w; x++){
        if(esPixelFondo(img.pixel(x,0))){
            visitado[x]=true;
            cola[final++]={x,0};
        }
        int idxAbajo=(h-1)*w+x;
        if(!visitado[idxAbajo] && esPixelFondo(img.pixel(x,h-1))){
            visitado[idxAbajo]=true;
            cola[final++]={x,h-1};
        }
    }
    for(int y=0; y<h; y++){
        int idxIzq=y*w;
        if(!visitado[idxIzq] && esPixelFondo(img.pixel(0,y))){
            visitado[idxIzq]=true;
            cola[final++]={0,y};
        }
        int idxDer=y*w+(w-1);
        if(!visitado[idxDer] && esPixelFondo(img.pixel(w-1,y))){
            visitado[idxDer]=true;
            cola[final++]={w-1,y};
        }
    }

    int dx[4]={1,-1,0,0};
    int dy[4]={0,0,1,-1};

    while(frente<final){
        PuntoFondo p=cola[frente++];
        img.setPixel(p.x,p.y,qRgba(0,0,0,0));

        for(int k=0; k<4; k++){
            int nx=p.x+dx[k];
            int ny=p.y+dy[k];
            if(nx>=0 && nx<w && ny>=0 && ny<h){
                int idx=ny*w+nx;
                if(!visitado[idx] && esPixelFondo(img.pixel(nx,ny))){
                    visitado[idx]=true;
                    cola[final++]={nx,ny};
                }
            }
        }
    }

    delete[] visitado;
    delete[] cola;

    int minX=w, minY=h, maxX=-1, maxY=-1;
    for(int y=0; y<h; y++){
        for(int x=0; x<w; x++){
            if(qAlpha(img.pixel(x,y))>10){
                if(x<minX) minX=x;
                if(y<minY) minY=y;
                if(x>maxX) maxX=x;
                if(y>maxY) maxY=y;
            }
        }
    }

    if(minX<=maxX && minY<=maxY){
        img=img.copy(minX,minY,maxX-minX+1,maxY-minY+1);
    }
    return QPixmap::fromImage(img);
}

void PopupSonido::actualizarControles(){
    if(audio==nullptr){
        return;
    }

    sliderMusica->blockSignals(true);
    sliderEfectos->blockSignals(true);

    int volM=audio->estaMusicaSilenciada() ? 0:audio->getVolumenMusica();
    int volE=audio->estanEfectosSilenciados() ? 0:audio->getVolumenEfectos();

    sliderMusica->setValue(volM);
    sliderEfectos->setValue(volE);

    lblMusica->setText(QString("Musica: %1%").arg(volM));
    lblEfectos->setText(QString("Efectos: %1%").arg(volE));

    btnMuteMusica->setText(audio->estaMusicaSilenciada() ? "Activar":"Silenciar");
    btnMuteEfectos->setText(audio->estanEfectosSilenciados() ? "Activar":"Silenciar");

    sliderMusica->blockSignals(false);
    sliderEfectos->blockSignals(false);
}

void PopupSonido::abrir(){
    if(parentWidget()!=nullptr){
        setGeometry(0,0,parentWidget()->width(),parentWidget()->height());
    }
    actualizarControles();
    raise();
    show();
}