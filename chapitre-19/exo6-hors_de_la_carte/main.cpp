#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    unsigned long long largeur = 0, hauteur = 0;
    long long limite = 0, extra = 0;
    if (!(std::cin >> largeur >> hauteur >> limite >> extra)) return 0;

    int N = 0;
    std::cin >> N;

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    unsigned long long octetsParImage = largeur * hauteur * 4ULL;
    unsigned long long economieTotale = 0;
    long long sauves = 0;

    for (int i = 0; i < N; ++i) {
        std::string nom;
        long long c = 0, v = 0, g = 0;
        std::cin >> nom >> c >> v >> g;

        long long nbImgAvant = c + v + g;
        long long uAvant = nbImgAvant + extra;
        unsigned long long oAvant = static_cast<unsigned long long>(nbImgAvant) * octetsParImage;
        bool tientAvant = (uAvant <= limite);

        long long packsGris = (g + 2LL) / 3LL;
        long long nbImgPaquet = c + v + packsGris;
        long long uPaquet = nbImgPaquet + extra;
        unsigned long long oPaquet = static_cast<unsigned long long>(nbImgPaquet) * octetsParImage;
        bool tientPaquet = (uPaquet <= limite);

        if (oAvant > oPaquet) {
            economieTotale += (oAvant - oPaquet);
        }
        if (!tientAvant && tientPaquet) {
            sauves++;
        }

        std::cout << nom
                  << " AVANT " << uAvant << " " << oAvant << " " << (tientAvant ? "TIENT" : "DEBORDE")
                  << " PAQUET " << uPaquet << " " << oPaquet << " " << (tientPaquet ? "TIENT" : "DEBORDE")
                  << "\n";
    }

    std::cout << "ECONOMIE " << economieTotale << "\n";
    std::cout << "SAUVES " << sauves << "\n";

    return 0;
}