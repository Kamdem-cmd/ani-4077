#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <cstdint>

struct Objet {
    std::string nom;
    unsigned long long espace;
    unsigned long long nuanceur;
    unsigned long long texture;
    uint32_t cle32;
    int ordreEntree;
};

bool doitPasserApres(const Objet& a, const Objet& b) {
    if (a.espace != b.espace) return a.espace > b.espace;
    if (a.nuanceur != b.nuanceur) return a.nuanceur > b.nuanceur;
    return a.texture > b.texture;
}

std::string formatHex8(uint32_t val) {
    std::ostringstream oss;
    oss << std::hex << std::nouppercase << std::setfill('0') << std::setw(8) << val;
    return oss.str();
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int BE = 0, BN = 0, BT = 0, N = 0;
    if (!(std::cin >> BE >> BN >> BT >> N)) return 0;

    unsigned long long maskE = (1ULL << BE) - 1ULL;
    unsigned long long maskN = (1ULL << BN) - 1ULL;
    unsigned long long maskT = (1ULL << BT) - 1ULL;

    unsigned long long shiftN = static_cast<unsigned long long>(BT);
    unsigned long long shiftE = static_cast<unsigned long long>(BN + BT);

    std::vector<Objet> objets(N);
    long long debordements = 0;

    for (int i = 0; i < N; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture;
        objets[i].ordreEntree = i;

        bool deborde = (objets[i].espace > maskE) ||
                       (objets[i].nuanceur > maskN) ||
                       (objets[i].texture > maskT);
        if (deborde) {
            debordements++;
        }

        unsigned long long re = objets[i].espace & maskE;
        unsigned long long rn = objets[i].nuanceur & maskN;
        unsigned long long rt = objets[i].texture & maskT;

        unsigned long long cle64 = (re << shiftE) | (rn << shiftN) | rt;
        objets[i].cle32 = static_cast<uint32_t>(cle64 & 0xFFFFFFFFULL);
    }

    for (int i = 0; i < N; ++i) {
        std::cout << objets[i].nom << " CLE " << formatHex8(objets[i].cle32) << "\n";
    }

    std::vector<Objet> bulles = objets;
    long long comparaisons = 0;
    long long echanges = 0;

    for (int i = 0; i <= N - 2; ++i) {
        for (int j = 0; j <= N - 2 - i; ++j) {
            comparaisons++;
            if (doitPasserApres(bulles[j], bulles[j + 1])) {
                std::swap(bulles[j], bulles[j + 1]);
                echanges++;
            }
        }
    }

    std::vector<Objet> parCle = objets;
    std::stable_sort(parCle.begin(), parCle.end(), [](const Objet& a, const Objet& b) {
        return a.cle32 < b.cle32;
    });

    std::cout << "BULLES";
    if (bulles.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const auto& o : bulles) std::cout << " " << o.nom;
    }
    std::cout << "\n";

    std::cout << "CLE";
    if (parCle.empty()) {
        std::cout << " AUCUN";
    } else {
        for (const auto& o : parCle) std::cout << " " << o.nom;
    }
    std::cout << "\n";

    std::cout << "COMPARAISONS " << comparaisons << " ECHANGES " << echanges << "\n";

    bool memeOrdre = (bulles.size() == parCle.size());
    for (size_t i = 0; i < bulles.size() && memeOrdre; ++i) {
        if (bulles[i].nom != parCle[i].nom) {
            memeOrdre = false;
        }
    }

    std::cout << "MEME ORDRE " << (memeOrdre ? "OUI" : "NON") << "\n";
    std::cout << "DEBORDEMENTS " << debordements << "\n";

    return 0;
}