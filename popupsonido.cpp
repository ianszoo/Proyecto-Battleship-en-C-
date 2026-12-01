#include "popupsonido.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QImage>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QtMath>

PopupSonido::PopupSonido(GestorAudio* audio, QWidget* parent)
    : QWidget(parent),
    audio(audio) {

    setObjectName("overlaySonido");
    if (parent != nullptr) {
        setGeometry(0, 0, parent->width(), parent->height());
    } else {
        setFixedSize(1024, 576);
    }
    setStyleSheet("#overlaySonido{ background-color: rgba(0, 0, 0, 165); }");

    imgPopupSonido = quitarFondoVerde(cargarImagen("popup_sonido"), true);

    QVBoxLayout* layoutFondo = new QVBoxLayout(this);
    layoutFondo->setAlignment(Qt::AlignCenter);

    panelSonido = new QLabel(this);
    panelSonido->setFixedSize(560, 360);
    panelSonido->setScaledContents(true);

    if (!imgPopupSonido.isNull()) {
        panelSonido->setPixmap(imgPopupSonido);
        panelSonido->setStyleSheet("background: transparent;");
    } else {
        panelSonido->setStyleSheet("background-color: #5c3317; border: 4px solid #e5a93c; border-radius: 10px;");
    }

    QVBoxLayout* layoutControles = new QVBoxLayout(panelSonido);
    layoutControles->setContentsMargins(75, 92, 75, 38);
    layoutControles->setSpacing(10);

    QString estiloTexto = "color: #fff2cc; font-weight: bold; font-size: 16px; background: transparent;";
    QString estiloBoton = "QPushButton{ background-color: #b86f28; color: white; font-weight: bold; border: 2px solid #f4c552; border-radius: 6px; padding: 6px 12px; }"
                          "QPushButton:hover{ background-color: #d68535; }";
    QString estiloSlider = "QSlider::groove:horizontal{ height: 10px; background: #2b1709; border: 1px solid #f4c552; border-radius: 5px; }"
                           "QSlider::sub-page:horizontal{ background: #e5a93c; border-radius: 5px; }"
                           "QSlider::handle:horizontal{ background: #ffd86b; border: 2px solid #5c3317; width: 20px; margin: -6px 0; border-radius: 10px; }";

    QHBoxLayout* filaMusica = new QHBoxLayout();
    lblMusica = new QLabel(panelSonido);
    lblMusica->setStyleSheet(estiloTexto);
    btnMuteMusica = new QPushButton(panelSonido);
    btnMuteMusica->setStyleSheet(estiloBoton);
    filaMusica->addWidget(lblMusica);
    filaMusica->addStretch();
    filaMusica->addWidget(btnMuteMusica);

    sliderMusica = new QSlider(Qt::Horizontal, panelSonido);
    sliderMusica->setRange(0, 100);
    sliderMusica->setStyleSheet(estiloSlider);

    QHBoxLayout* filaEfectos = new QHBoxLayout();
    lblEfectos = new QLabel(panelSonido);
    lblEfectos->setStyleSheet(estiloTexto);
    btnMuteEfectos = new QPushButton(panelSonido);
    btnMuteEfectos->setStyleSheet(estiloBoton);
    filaEfectos->addWidget(lblEfectos);
    filaEfectos->addStretch();
    filaEfectos->addWidget(btnMuteEfectos);

    sliderEfectos = new QSlider(Qt::Horizontal, panelSonido);
    sliderEfectos->setRange(0, 100);
    sliderEfectos->setStyleSheet(estiloSlider);

    btnCerrarSonido = new QPushButton("LISTO", panelSonido);
    btnCerrarSonido->setStyleSheet(estiloBoton);
    btnCerrarSonido->setFixedWidth(140);

    layoutControles->addLayout(filaMusica);
    layoutControles->addWidget(sliderMusica);
    layoutControles->addSpacing(8);
    layoutControles->addLayout(filaEfectos);
    layoutControles->addWidget(sliderEfectos);
    layoutControles->addStretch();
    layoutControles->addWidget(btnCerrarSonido, 0, Qt::AlignCenter);

    layoutFondo->addWidget(panelSonido);

    connect(sliderMusica, &QSlider::valueChanged, this, [this](int val) {
        if (this->audio != nullptr) this->audio->setVolumenMusica(val);
        actualizarControles();
        emit volumenCambiado();
    });

    connect(sliderEfectos, &QSlider::valueChanged, this, [this](int val) {
        if (this->audio != nullptr) this->audio->setVolumenEfectos(val);
        actualizarControles();
        emit volumenCambiado();
    });

    connect(btnMuteMusica, &QPushButton::clicked, this, [this]() {
        if (this->audio != nullptr) {
            this->audio->reproducirClic();
            this->audio->alternarMuteMusica();
        }
        actualizarControles();
        emit volumenCambiado();
    });

    connect(btnMuteEfectos, &QPushButton::clicked, this, [this]() {
        if (this->audio != nullptr) {
            this->audio->alternarMuteEfectos();
            this->audio->reproducirClic();
        }
        actualizarControles();
        emit volumenCambiado();
    });

    connect(btnCerrarSonido, &QPushButton::clicked, this, [this]() {
        if (this->audio != nullptr) this->audio->reproducirClic();
        hide();
    });

    actualizarControles();
    hide();
}

QPixmap PopupSonido::cargarImagen(const QString& nombreBase) {
    const char* ext[] = { "", ".png", ".jpg", ".jpeg" };
    const char* prefijosQrc[] = {
        ":/new/prefix1/imagenes/",
        ":/new/prefix1/",
        ":/imagenes/"
    };

    for (int p = 0; p < 3; p++) {
        for (int e = 0; e < 4; e++) {
            QString ruta = QString(prefijosQrc[p]) + nombreBase + ext[e];
            QPixmap pix(ruta);
            if (!pix.isNull()) {
                return pix;
            }
        }
    }

    QString bases[2] = { QCoreApplication::applicationDirPath(), QDir::currentPath() };
    for (int b = 0; b < 2; b++) {
        QDir dir(bases[b]);
        for (int niv = 0; niv < 5; niv++) {
            QString carpeta = dir.filePath("imagenes");
            if (QDir(carpeta).exists()) {
                for (int e = 0; e < 4; e++) {
                    QString ruta = carpeta + "/" + nombreBase + ext[e];
                    if (QFile::exists(ruta)) {
                        QPixmap pix(ruta);
                        if (!pix.isNull()) {
                            return pix;
                        }
                    }
                }
            }
            if (!dir.cdUp()) break;
        }
    }
    return QPixmap();
}

QPixmap PopupSonido::quitarFondoVerde(const QPixmap& origen, bool recortar) {
    if (origen.isNull()) {
        return origen;
    }

    QImage img = origen.toImage().convertToFormat(QImage::Format_ARGB32);
    int minX = img.width();
    int minY = img.height();
    int maxX = -1;
    int maxY = -1;

    for (int y = 0; y < img.height(); y++) {
        for (int x = 0; x < img.width(); x++) {
            QRgb px = img.pixel(x, y);
            int r = qRed(px);
            int g = qGreen(px);
            int b = qBlue(px);
            if (g > r + 18 && g > b + 18) {
                img.setPixel(x, y, qRgba(0, 0, 0, 0));
            } else {
                if (x < minX) minX = x;
                if (y < minY) minY = y;
                if (x > maxX) maxX = x;
                if (y > maxY) maxY = y;
            }
        }
    }

    if (recortar && minX <= maxX && minY <= maxY) {
        img = img.copy(minX, minY, maxX - minX + 1, maxY - minY + 1);
    }
    return QPixmap::fromImage(img);
}

QPixmap PopupSonido::limpiarFondoSprite(const QPixmap& origen) {
    if (origen.isNull()) {
        return origen;
    }

    QImage img = origen.toImage().convertToFormat(QImage::Format_ARGB32);
    int w = img.width();
    int h = img.height();
    if (w <= 0 || h <= 0) return origen;

    QRgb esquina = img.pixel(0, 0);
    if (qAlpha(esquina) > 10) {
        int bgR = qRed(esquina);
        int bgG = qGreen(esquina);
        int bgB = qBlue(esquina);

        int total = w * h;
        bool* visitado = new bool[total];
        int* qx = new int[total];
        int* qy = new int[total];
        for (int i = 0; i < total; i++) {
            *(visitado + i) = false;
        }

        int head = 0;
        int tail = 0;

        auto intentarEncolar = [&](int x, int y) {
            if (x < 0 || x >= w || y < 0 || y >= h) return;
            int idx = y * w + x;
            if (*(visitado + idx)) return;
            QRgb px = img.pixel(x, y);
            int r = qRed(px), g = qGreen(px), b = qBlue(px);
            int diff = qAbs(r - bgR) + qAbs(g - bgG) + qAbs(b - bgB);
            bool esVerde = (g > r + 18 && g > b + 18);
            if (diff <= 55 || esVerde || qAlpha(px) <= 10) {
                *(visitado + idx) = true;
                *(qx + tail) = x;
                *(qy + tail) = y;
                tail++;
            }
        };

        for (int x = 0; x < w; x++) {
            intentarEncolar(x, 0);
            intentarEncolar(x, h - 1);
        }
        for (int y = 0; y < h; y++) {
            intentarEncolar(0, y);
            intentarEncolar(w - 1, y);
        }

        while (head < tail) {
            int cx = *(qx + head);
            int cy = *(qy + head);
            head++;
            img.setPixel(cx, cy, qRgba(0, 0, 0, 0));

            intentarEncolar(cx + 1, cy);
            intentarEncolar(cx - 1, cy);
            intentarEncolar(cx, cy + 1);
            intentarEncolar(cx, cy - 1);
        }

        delete[] visitado;
        delete[] qx;
        delete[] qy;
    }

    int minX = w, minY = h, maxX = -1, maxY = -1;
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (qAlpha(img.pixel(x, y)) > 10) {
                if (x < minX) minX = x;
                if (y < minY) minY = y;
                if (x > maxX) maxX = x;
                if (y > maxY) maxY = y;
            }
        }
    }

    if (minX <= maxX && minY <= maxY) {
        img = img.copy(minX, minY, maxX - minX + 1, maxY - minY + 1);
    }
    return QPixmap::fromImage(img);
}

void PopupSonido::actualizarControles() {
    if (audio == nullptr) return;

    sliderMusica->blockSignals(true);
    sliderEfectos->blockSignals(true);

    int volM = audio->estaMusicaSilenciada() ? 0 : audio->getVolumenMusica();
    int volE = audio->estanEfectosSilenciados() ? 0 : audio->getVolumenEfectos();

    sliderMusica->setValue(volM);
    sliderEfectos->setValue(volE);

    lblMusica->setText(QString("Musica: %1%").arg(volM));
    lblEfectos->setText(QString("Efectos: %1%").arg(volE));

    btnMuteMusica->setText(audio->estaMusicaSilenciada() ? "Activar" : "Silenciar");
    btnMuteEfectos->setText(audio->estanEfectosSilenciados() ? "Activar" : "Silenciar");

    sliderMusica->blockSignals(false);
    sliderEfectos->blockSignals(false);
}

void PopupSonido::abrir() {
    if (parentWidget() != nullptr) {
        setGeometry(0, 0, parentWidget()->width(), parentWidget()->height());
    }
    actualizarControles();
    raise();
    show();
}