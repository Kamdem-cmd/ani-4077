#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Objet {
    std::string nom;
    std::string espace;
    long long nuanceur;
    long long texture;
    int ordreSoumission;
    int rangTrie;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Objet> objets(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture;
        objets[i].ordreSoumission = i;
        objets[i].rangTrie = 0;
    }

    std::vector<int> indicesTries(N);
    for (int i = 0; i < N; ++i) indicesTries[i] = i;

    std::stable_sort(indicesTries.begin(), indicesTries.end(), [&](int a, int b) {
        const Objet& oa = objets[a];
        const Objet& ob = objets[b];
        if (oa.espace != ob.espace) {
            return oa.espace == "MONDE";
        }
        if (oa.nuanceur != ob.nuanceur) {
            return oa.nuanceur < ob.nuanceur;
        }
        return oa.texture < ob.texture;
    });

    for (int rank = 0; rank < N; ++rank) {
        objets[indicesTries[rank]].rangTrie = rank;
    }

    for (int i = 0; i < N; ++i) {
        int a = objets[i].ordreSoumission;
        int b = objets[i].rangTrie;
        long long teinte = (N == 1) ? 0LL : (static_cast<long long>(b) * 100LL) / (N - 1);
        std::cout << objets[i].nom << " SANS " << a << " AVEC " << b << " TEINTE " << teinte << "\n";
    }

    long long sauts = 0;
    for (int i = 0; i + 1 < N; ++i) {
        if (objets[i + 1].rangTrie != objets[i].rangTrie + 1) {
            sauts++;
        }
    }

    std::cout << "SAUTS " << sauts << "\n";
    std::cout << "DERNIER " << objets[indicesTries[N - 1]].nom << "\n";

    return 0;
}