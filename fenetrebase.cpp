#include "fenetrebase.h"
#include "ui_fenetrebase.h"
#include <QPixmap>
#include <QDebug>

FenetreBase::FenetreBase(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::FenetreBase)
{
    ui->setupUi(this);

    // Connexions des signaux/slots
    connect(ui->pushButtonFaire, SIGNAL(clicked()), this, SLOT(on_Test()));
    connect(ui->horizontalSlider_Cor, SIGNAL(valueChanged(int)), this, SLOT(on_SliderBougeCor()));
    connect(ui->horizontalSlider, SIGNAL(valueChanged(int)), this, SLOT(on_SliderBouge()));
    connect(ui->horizontalSlider_Sag, SIGNAL(valueChanged(int)), this, SLOT(on_SliderBougeSag()));
    connect(ui->checkBox_LUT, SIGNAL(stateChanged(int)), this, SLOT(on_Test()));
    connect(ui->spinBox_LUT_Min, SIGNAL(valueChanged(int)), this, SLOT(on_Test()));
    connect(ui->spinBox_LUT_Max, SIGNAL(valueChanged(int)), this, SLOT(on_Test()));

}


void FenetreBase::on_Test()
{

    QString selected = ui->comboBox_Patient->currentText();

    QString basePath;
    if (selected == "Patient 1") {
        basePath = "/Users/marielauzeral/Desktop/tdm-patient/Patient1.";
    } else if (selected == "Patient 2") {
        basePath = "/Users/marielauzeral/Desktop/tdm-patient/Patient2.";
    } else {
        basePath = ""; // ou message d'erreur
    }

    m_Bloc3D.loadASCII(basePath.toStdString());

    // Dimensions
    int dimZ = m_Bloc3D.getDimZ();  // profondeur → axiale
    int dimY = m_Bloc3D.getDimY();  // hauteur → coronale
    int dimX = m_Bloc3D.getDimX();  // largeur → sagittale

    // Slider Axial (axe Z)
    ui->horizontalSlider->setMinimum(0);
    ui->horizontalSlider->setMaximum(dimZ - 1);
    ui->horizontalSlider->setValue(dimZ / 2);

    // Slider Coronal (axe Y)
    ui->horizontalSlider_Cor->setMinimum(0);
    ui->horizontalSlider_Cor->setMaximum(dimY - 1);
    ui->horizontalSlider_Cor->setValue(dimY / 2);

    // Slider Sagittal (axe X)
    ui->horizontalSlider_Sag->setMinimum(0);
    ui->horizontalSlider_Sag->setMaximum(dimX - 1);
    ui->horizontalSlider_Sag->setValue(dimX / 2);


    bool useLUT = ui->checkBox_LUT->isChecked();
    int lutMin = ui->spinBox_LUT_Min->value();
    int lutMax = ui->spinBox_LUT_Max->value();

    QString lutType = ui->comboBox_LUT_Type->currentText();
    bool isJet = (lutType == "Jet");



    // Affichage de la coupe axiale

    if (useLUT) {
        if (isJet)
            m_Image = m_Bloc3D.applyLUT_Jet(m_Bloc3D.getSlice(50), lutMin, lutMax);
        else
            m_Image = m_Bloc3D.applyLUT(m_Bloc3D.getSlice(50), lutMin, lutMax);
    } else {
        m_Image = m_Bloc3D.qimageFromCoupe(50);
    }


    QPixmap pixAxiale = QPixmap::fromImage(m_Image)
                            .scaled(ui->Axiale->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->Axiale->setPixmap(pixAxiale);



    // Affichage de la coupe Coronale

    if (useLUT) {
        if (isJet)
            m_ImageCor = m_Bloc3D.applyLUT_Jet(m_Bloc3D.getSliceCor(50), lutMin, lutMax);
        else
            m_ImageCor = m_Bloc3D.applyLUT(m_Bloc3D.getSliceCor(50), lutMin, lutMax);
    } else {
        m_ImageSag = m_Bloc3D.GetSagView(50);
    }
    QPixmap pixCor = QPixmap::fromImage(m_ImageCor)
                         .scaled(ui->Coronale->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->Coronale->setPixmap(pixCor);



    // Affichage de la coupe sagittale centrale

    int x_centered = dimX / 2;

    if (useLUT) {
        if (isJet)
            m_ImageSag = m_Bloc3D.applyLUT_Jet(m_Bloc3D.getSliceSag(x_centered), lutMin, lutMax);
        else
            m_ImageSag = m_Bloc3D.applyLUT(m_Bloc3D.getSliceSag(x_centered), lutMin, lutMax);
    } else {
        m_ImageSag = m_Bloc3D.GetSagView(x_centered);
    }

    QPixmap pixSag = QPixmap::fromImage(m_ImageSag)
                         .scaled(ui->Sagittale->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ui->Sagittale->setPixmap(pixSag);


    // Affichage DRR

    m_ImageDRR = m_Bloc3D.GetDrrView();

    int side = std::min(ui->DRR->width(), ui->DRR->height());
    QPixmap pix = QPixmap::fromImage(m_ImageDRR)
                      .scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->DRR->setPixmap(pix);



}

/*
SANS LUT

    // Affichage de la coupe Coronale

    m_ImageCor = m_Bloc3D.GetCorView(50);
    QPixmap pixCor = QPixmap::fromImage(m_ImageCor).scaled(ui->Coronale->size(), Qt::KeepAspectRatio);
    ui->Coronale->setPixmap(pixCor);
    ui->Coronale->show();


    // Affichage de la coupe Sagittale

    m_ImageSag = m_Bloc3D.GetSagView(50);
    QPixmap pixSag = QPixmap::fromImage(m_ImageSag).scaled(ui->Sagittale->size(), Qt::KeepAspectRatio);
    ui->Sagittale->setPixmap(pixSag);
    ui->Sagittale->show();
*/


void FenetreBase::on_SliderBouge() {
    int z = ui->horizontalSlider->value();
    m_Image = m_Bloc3D.qimageFromCoupe(z);

    int side = std::min(ui->Axiale->width(), ui->Axiale->height());
    QPixmap pix = QPixmap::fromImage(m_Image)
                      .scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->Axiale->setPixmap(pix);
}


void FenetreBase::on_SliderBougeCor() {
    int y = ui->horizontalSlider_Cor->value();
    m_ImageCor = m_Bloc3D.GetCorView(y);

    int side = std::min(ui->Coronale->width(), ui->Coronale->height());
    QPixmap pix = QPixmap::fromImage(m_ImageCor)
                      .scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->Coronale->setPixmap(pix);
}


void FenetreBase::on_SliderBougeSag() {
    int x = ui->horizontalSlider_Sag->value();
    m_ImageSag = m_Bloc3D.GetSagView(x);

    int side = std::min(ui->Sagittale->width(), ui->Sagittale->height());
    QPixmap pix = QPixmap::fromImage(m_ImageSag)
                      .scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->Sagittale->setPixmap(pix);
}


void FenetreBase::afficherDRR() {
    m_ImageDRR = m_Bloc3D.GetDrrView(); // projection sur X (plan ZY)

    int side = std::min(ui->DRR->width(), ui->DRR->height());
    QPixmap pix = QPixmap::fromImage(m_ImageDRR)
                      .scaled(side, side, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    ui->DRR->setPixmap(pix);
}




// Destructeur

FenetreBase::~FenetreBase()
{
    delete ui;
}
