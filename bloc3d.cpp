#include "bloc3d.h"
#include <fstream>
#include <sstream>
#include <QColor>


bloc3d::bloc3d() {
    m_SizeXY = 0;
    m_SizeZ = 0;
    m_Bloc3D.clear();
}

bloc3d::bloc3d(int a_size) {
    init(a_size);
}

bloc3d::~bloc3d() {}

void bloc3d::changeBlocSize(int a_size) {
    init(a_size);
}

void bloc3d::init(int a_size) {
    m_SizeXY = a_size;
    m_SizeZ = a_size;
    m_Bloc3D.resize(m_SizeXY);
    for (int i = 0; i < m_SizeXY; ++i) {
        m_Bloc3D[i].resize(m_SizeXY);
        for (int j = 0; j < m_SizeXY; ++j) {
            m_Bloc3D[i][j].resize(m_SizeZ, 0.0);
        }
    }
    reset();
}

void bloc3d::reset() {
    for (int i = 0; i < m_SizeXY; ++i)
        for (int j = 0; j < m_SizeXY; ++j)
            for (int k = 0; k < m_SizeZ; ++k)
                m_Bloc3D[i][j][k] = 0.0;
}


bool bloc3d::loadASCII(string prefix) {
    m_Bloc3D.clear();
    vector<vector<double>> slice;
    vector<double> row;
    string line;
    double val;

    for (int k = 0; k < 191; ++k) {
        ostringstream stream;
        stream << (k + 1 < 10 ? "00" : (k + 1 < 100 ? "0" : "")) << k + 1;
        string path = prefix + stream.str() + ".txt";

        ifstream file(path);
        if (file) {
            for (int i = 0; i < 512; ++i) {
                row.clear();
                for (int j = 0; j < 512; ++j) {
                    getline(file, line, (j == 511 ? '\n' : '\t'));
                    istringstream iss(line);
                    iss >> val;
                    row.push_back(val);
                }
                slice.push_back(row);
            }
            m_Bloc3D.push_back(slice);
            slice.clear();
        } else {
            cout << "Erreur : fichier introuvable → " << path << endl;
            return false;
        }
    }

    m_SizeZ = static_cast<int>(m_Bloc3D.size());
    return true;
}




QImage bloc3d::qimageFromCoupe(int coupe) {
    const auto& slice = m_Bloc3D.at(coupe);

    int dimY = slice.size();
    int dimX = slice[0].size();

    QImage img(dimX, dimY, QImage::Format_RGB16);
    img.fill(Qt::black);

    for (int i = 0; i < dimY; ++i) {
        const auto& row = slice.at(i);
        for (int j = 0; j < dimX; ++j) {
            int val = static_cast<int>(255 * row.at(j) / 4096.0);
            val = qBound(0, val, 255);
            img.setPixel(j, i, qRgb(val, val, val));  // j = x, i = y
        }
    }

    return img;
}



// Coronale


int bloc3d::getDimZ() const {
    return m_Bloc3D.size();
}

int bloc3d::getDimY() const {
    if (m_Bloc3D.empty()) return 0;
    return m_Bloc3D[0].size();  // Hauteur = Y
}

int bloc3d::getDimX() const {
    if (m_Bloc3D.empty()) return 0;
    return m_Bloc3D[0][0].size(); // X = largeur
}




QImage bloc3d::GetCorView(int y) {
    int dimZ = m_Bloc3D.size();              // profondeur (nb de slices)
    int dimX = m_Bloc3D[0][0].size();        // largeur (X)

    QImage img(dimX, dimZ, QImage::Format_RGB16); // largeur = X, hauteur = Z
    img.fill(Qt::black);

    for (int z = 0; z < dimZ; ++z) {
        for (int x = 0; x < dimX; ++x) {
            int val = static_cast<int>(255 * m_Bloc3D[z][y][x] / 4096.0);
            val = qBound(0, val, 255);
            img.setPixel(x, z, qRgb(val, val, val));  // (x horizontal, z vertical)
        }
    }

    return img;
}


// Sagittale


QImage bloc3d::GetSagView(int x) {
    int dimZ = getDimZ();  // profondeur (nb de slices)
    int dimY = getDimY();  // hauteur (nb lignes)

    QImage img(dimZ, dimY, QImage::Format_RGB16); // largeur = Z, hauteur = Y
    img.fill(Qt::black);

    for (int y = 0; y < dimY; ++y) {
        for (int z = 0; z < dimZ; ++z) {
            double val = m_Bloc3D[z][y][x];
            int gray = static_cast<int>(255.0 * val / 4096.0);
            gray = qBound(0, gray, 255);
            img.setPixel(z, y, qRgb(gray, gray, gray)); // z = horizontal, y = vertical
        }
    }

    return img;
}



// DRR Coronal



QImage bloc3d::GetDrrView() {
    if (m_Bloc3D.empty()) return QImage();

    int dimZ = getDimZ();  // nb de slices
    int dimY = getDimY();  // hauteur (lignes)
    int dimX = getDimX();  // largeur (colonnes)

    QImage img(dimX, dimY, QImage::Format_RGB32); // plan XY
    img.fill(Qt::black);

    for (int y = 0; y < dimY; ++y) {
        for (int x = 0; x < dimX; ++x) {
            double sum = 0.0;
            for (int z = 0; z < dimZ; ++z) {
                sum += m_Bloc3D[z][y][x]; // projection sur Z
            }

            int val = static_cast<int>(255.0 * sum / (4096.0 * dimZ));
            val = qBound(0, val, 255);
            img.setPixel(x, y, qRgb(val, val, val)); // x = horizontal, y = vertical
        }
    }

    return img;
}



std::vector<std::vector<double>> bloc3d::getSlice(int z) const {
    if (z >= 0 && z < static_cast<int>(m_Bloc3D.size()))
    {
        return m_Bloc3D[z];
    } else {
        std::vector<std::vector<double>> empty(512, std::vector<double>(512, 0.0));
        return empty;
    }
}


// LUT gris

QImage bloc3d::applyLUT(const std::vector<std::vector<double>> &slice, int min, int max) {
    QImage img(512, 512, QImage::Format_RGB16);
    img.fill(Qt::black);

    for (int i = 0; i < 512; ++i) {
        for (int j = 0; j < 512; ++j) {
            double val = slice[i][j];

            // Clamp entre min et max
            val = std::max(static_cast<double>(min), std::min(static_cast<double>(max), val));

            // Mapping linéaire vers [0, 255]
            int gray = static_cast<int>(255.0 * (val - min) / (max - min));
            gray = qBound(0, gray, 255);

            img.setPixel(j, i, qRgb(gray, gray, gray));
        }
    }

    return img;
}


// LUT jet

QImage bloc3d::applyLUT_Jet(const std::vector<std::vector<double>> &slice, int min, int max) {
    QImage img(512, 512, QImage::Format_RGB32);
    img.fill(Qt::black);

    for (int i = 0; i < 512; ++i) {
        for (int j = 0; j < 512; ++j) {
            double val = slice[i][j];
            val = std::clamp(val, static_cast<double>(min), static_cast<double>(max));
            double norm = (val - min) / (max - min);  // normalize [0–1]

            int r = static_cast<int>(255 * std::min(std::max(1.5 - std::abs(4.0 * norm - 3.0), 0.0), 1.0));
            int g = static_cast<int>(255 * std::min(std::max(1.5 - std::abs(4.0 * norm - 2.0), 0.0), 1.0));
            int b = static_cast<int>(255 * std::min(std::max(1.5 - std::abs(4.0 * norm - 1.0), 0.0), 1.0));

            img.setPixel(j, i, qRgb(r, g, b));
        }
    }

    return img;
}


typedef std::vector<std::vector<double>> Slice2D;

// CORONALE : extraction selon Y
Slice2D bloc3d::getSliceCor(int y) const {
    int dimZ = m_Bloc3D.size();
    int dimX = m_Bloc3D[0][0].size();

    Slice2D slice(dimZ, std::vector<double>(dimX, 0.0));
    for (int z = 0; z < dimZ; ++z) {
        for (int x = 0; x < dimX; ++x) {
            slice[z][x] = m_Bloc3D[z][y][x];
        }
    }
    return slice;
}

// SAGITTALE : extraction selon X
Slice2D bloc3d::getSliceSag(int x) const {
    int dimZ = m_Bloc3D.size();
    int dimY = m_Bloc3D[0].size();

    Slice2D slice(dimZ, std::vector<double>(dimY, 0.0));
    for (int z = 0; z < dimZ; ++z) {
        for (int y = 0; y < dimY; ++y) {
            slice[z][y] = m_Bloc3D[z][y][x];
        }
    }
    return slice;
}


