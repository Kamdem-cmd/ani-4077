#include <iostream>
#include <string>
#include <map>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::map<std::string, std::string> usageParNom;

    long long posees = 0;
    long long couleurs = 0;
    long long donnees = 0;
    long long remplois = 0;
    long long conflits = 0;
    unsigned long long octetsTotal = 0;
    unsigned long long estimeTotal = 0;

    for (int k = 1; k <= N; ++k) {
        std::string nom, usage;
        unsigned long long w = 0, h = 0;
        int mipmaps = 0;
        std::cin >> nom >> usage >> w >> h >> mipmaps;

        auto it = usageParNom.find(nom);
        if (it == usageParNom.end()) {
            usageParNom[nom] = usage;
            posees++;
            std::string espace;
            if (usage == "COULEUR") {
                espace = "SRGB";
                couleurs++;
            } else {
                espace = "LINEAIRE";
                donnees++;
            }

            unsigned long long base = w * h * 4ULL;
            unsigned long long exactBytes = base;
            if (mipmaps == 1) {
                unsigned long long cw = w;
                unsigned long long ch = h;
                while (cw > 1ULL || ch > 1ULL) {
                    cw = std::max(1ULL, cw / 2ULL);
                    ch = std::max(1ULL, ch / 2ULL);
                    exactBytes += cw * ch * 4ULL;
                }
            }

            unsigned long long estBytes = (mipmaps == 1) ? (base + base / 3ULL) : base;

            octetsTotal += exactBytes;
            estimeTotal += estBytes;

            std::cout << k << " NOUVELLE " << nom << " " << espace << " " << exactBytes << "\n";
        } else if (it->second == usage) {
            remplois++;
            std::cout << k << " REEMPLOI " << nom << "\n";
        } else {
            conflits++;
            std::cout << k << " CONFLIT " << nom << " DEJA " << it->second << "\n";
        }
    }

    std::cout << "POSEES " << posees
              << " COULEURS " << couleurs
              << " DONNEES " << donnees
              << " REEMPLOIS " << remplois
              << " CONFLITS " << conflits << "\n";

    std::cout << "OCTETS " << octetsTotal << " ESTIME " << estimeTotal << "\n";

    return 0;
}