#ifndef FENETREBASE_H
#define FENETREBASE_H

#include <QMainWindow>
#include <QImage>
#include <QLabel>
#include "bloc3d.h"

QT_BEGIN_NAMESPACE
namespace Ui { class FenetreBase; }
QT_END_NAMESPACE

class FenetreBase : public QMainWindow
{
    Q_OBJECT

public:
    explicit FenetreBase(QWidget *parent = nullptr);
    ~FenetreBase();

private slots:
    void on_Test();
    void on_SliderBouge();
    void on_SliderBougeCor();
    void on_SliderBougeSag();
    void afficherDRR();

private:
    Ui::FenetreBase *ui;

    QImage m_Image;
    QImage m_ImageCor;
    QImage m_ImageSag;
    QImage m_ImageDRR;

    bloc3d m_Bloc3D;

    //QLabel m_ImageLabel;
    //QLabel m_ImageLabelCor;
    //QLabel m_ImageLabelSag;
    //QLabel m_ImageLabelDRR;
};

#endif // FENETREBASE_H
