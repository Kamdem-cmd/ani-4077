#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

struct Image {
    int L = 0;
    int H = 0;
    std::vector<unsigned char> pixels;
    unsigned long long octets = 0;
    unsigned long long somme = 0;
};

Image readImage() {
    Image img;
    std::string tag;
    std::cin >> tag >> img.L >> img.H;

    std::string header = "P6\n" + std::to_string(img.L) + " " + std::to_string(img.H) + "\n255\n";
    unsigned long long a = 1;
    unsigned long long b = 0;

    for (unsigned char c : header) {
        a = (a + c) % 65521ULL;
        b = (b + a) % 65521ULL;
    }

    size_t totalComponents = static_cast<size_t>(img.L) * static_cast<size_t>(img.H) * 3;
    img.pixels.resize(totalComponents);

    for (size_t i = 0; i < totalComponents; ++i) {
        int val = 0;
        std::cin >> val;
        unsigned char byteVal = static_cast<unsigned char>(val);
        img.pixels[i] = byteVal;
        a = (a + byteVal) % 65521ULL;
        b = (b + a) % 65521ULL;
    }

    img.octets = header.size() + totalComponents;
    img.somme = (b * 65536ULL) + a;
    return img;
}

std::string formatHex8(unsigned long long val) {
    std::ostringstream oss;
    oss << std::hex << std::nouppercase << std::setfill('0') << std::setw(8) << val;
    return oss.str();
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    Image A = readImage();
    Image B = readImage();

    std::cout << "A TAILLE " << A.L << " " << A.H << " OCTETS " << A.octets << " SOMME " << formatHex8(A.somme) << "\n";
    std::cout << "B TAILLE " << B.L << " " << B.H << " OCTETS " << B.octets << " SOMME " << formatHex8(B.somme) << "\n";

    bool identiques = (A.somme == B.somme);
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << "\n";

    if (A.L != B.L || A.H != B.H) {
        std::cout << "DIFFERENCES TAILLE\n";
        std::cout << "PREMIERE AUCUNE\n";
    } else {
        long long diffCount = 0;
        int firstX = -1;
        int firstY = -1;

        for (int y = 0; y < A.H; ++y) {
            for (int x = 0; x < A.L; ++x) {
                size_t idx = (static_cast<size_t>(y) * A.L + x) * 3;
                if (A.pixels[idx] != B.pixels[idx] ||
                    A.pixels[idx + 1] != B.pixels[idx + 1] ||
                    A.pixels[idx + 2] != B.pixels[idx + 2]) {
                    diffCount++;
                    if (firstX == -1) {
                        firstX = x;
                        firstY = y;
                    }
                }
            }
        }

        std::cout << "DIFFERENCES " << diffCount << "\n";
        if (firstX == -1) {
            std::cout << "PREMIERE AUCUNE\n";
        } else {
            std::cout << "PREMIERE " << firstX << " " << firstY << "\n";
        }
    }

    return 0;
}