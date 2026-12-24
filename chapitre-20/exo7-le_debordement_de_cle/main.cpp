#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>

struct Objet {
    std::string nom;
    uint64_t espace;
    uint64_t materiau;
    double profondeur;
    uint64_t cle;
    uint64_t eRelu;
    uint64_t mRelu;
    uint64_t pRelu;
    int ordreEntree;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string mode;
    int N = 0;
    if (!(std::cin >> mode >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    const uint64_t MAX_P = (1ULL << 38) - 1ULL; // 274877906943
    const uint64_t MASK_M = (1ULL << 24) - 1ULL; // 16777215

    std::vector<Objet> objs(N);
    long long sauts = 0;

    for (int i = 0; i < N; ++i) {
        Objet& o = objs[i];
        std::cin >> o.nom >> o.espace >> o.materiau >> o.profondeur;
        o.ordreEntree = i;

        double val = o.profondeur;
        if (val < 0.0) val = 0.0;
        val *= 1000.0;

        if (mode == "SATURE" && val > static_cast<double>(MAX_P)) {
            val = static_cast<double>(MAX_P);
        }

        uint64_t v = static_cast<uint64_t>(val);
        o.cle = (o.espace << 62) | (o.materiau << 38) | v;

        o.eRelu = o.cle >> 62;
        o.mRelu = (o.cle >> 38) & MASK_M;
        o.pRelu = o.cle & MAX_P;

        if (o.eRelu != o.espace || o.mRelu != o.materiau) {
            sauts++;
        }

        std::cout << o.nom << " "
                  << std::uppercase << std::hex << std::setw(16) << std::setfill('0') << o.cle
                  << std::dec << std::setfill(' ')
                  << " ESPACE " << o.eRelu
                  << " MATERIAU " << o.mRelu
                  << " PROFONDEUR " << o.pRelu << "\n";
    }

    std::vector<Objet> tries = objs;
    std::stable_sort(tries.begin(), tries.end(), [](const Objet& a, const Objet& b) {
        return a.cle < b.cle;
    });

    std::cout << "ORDRE";
    for (const auto& o : tries) {
        std::cout << " " << o.nom;
    }
    std::cout << "\n";
    std::cout << "SAUTS " << sauts << "\n";
    return 0;
}