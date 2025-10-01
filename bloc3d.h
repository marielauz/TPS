#ifndef BLOC3D_H
#define BLOC3D_H

#include <QImage>
#include <vector>
#include <iostream>

using namespace std;

class bloc3d
{
public:
    bloc3d();                      // constructeur vide
    bloc3d(int a_size);            // constructeur avec taille initiale
    virtual ~bloc3d();             // destructeur

    bool loadASCII(string a_prefix);   // chargement d’images ASCII (type Patient1.001.txt etc.)

    QImage GetCorView(int y);
    QImage GetSagView(int x);
    QImage qimageFromCoupe(int coupe); // vue axiale
    //QImage GetCorView(int y);
    //QImage GetSagView(int x);
    QImage GetDrrView();
    QImage applyLUT(const std::vector<std::vector<double>> &slice, int min, int max);
    QImage applyLUT_Jet(const std::vector<std::vector<double>> &slice, int min, int max);


    std::vector<std::vector<double>> getSlice(int z) const;         // coupe axiale
    std::vector<std::vector<double>> getSliceCor(int y) const;      // coupe coronale
    std::vector<std::vector<double>> getSliceSag(int x) const;      // coupe sagittale


    void changeBlocSize(int a_size);   // redimensionnement
    int getDimY() const;
    int getDimX() const;
    int getDimZ() const;
    int getSizeXY();
    int getSizeZ();
    double getValue(int x, int y, int z);

private:
    void init(int a_size); // initialise et alloue
    void reset();          // met tout à zéro

    vector<vector<vector<double>>> m_Bloc3D;
    int m_SizeXY;
    int m_SizeZ;
};

#endif // BLOC3D_H
