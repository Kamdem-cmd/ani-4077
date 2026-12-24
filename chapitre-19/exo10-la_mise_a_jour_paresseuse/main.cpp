#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Materiau {
    std::string nom;
    long long nuanceur;
    long long couleur;
};

struct ObjetDessin {
    std::string espace;
    int matIdx;
    long long nuanceur;
    long long couleur;
    int ordreSoumission;
};

struct Compteurs {
    long long materiaux = 0;
    long long nuanceurs = 0;
    long long textures = 0;
};

Compteurs compterChangements(const std::vector<ObjetDessin>& seq) {
    Compteurs c;
    if (seq.empty()) return c;

    c.materiaux = 1;
    c.nuanceurs = 1;
    c.textures = 1;

    for (size_t i = 1; i < seq.size(); ++i) {
        if (seq[i].matIdx != seq[i - 1].matIdx) c.materiaux++;
        if (seq[i].nuanceur != seq[i - 1].nuanceur) c.nuanceurs++;
        if (seq[i].couleur != seq[i - 1].couleur) c.textures++;
    }
    return c;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int M = 0;
    if (!(std::cin >> M)) return 0;

    std::vector<Materiau> mats(M);
    for (int i = 0; i < M; ++i) {
        std::cin >> mats[i].nom >> mats[i].nuanceur >> mats[i].couleur;
    }

    int O = 0;
    std::cin >> O;

    std::vector<ObjetDessin> soumis;
    long long refuses = 0;

    for (int i = 0; i < O; ++i) {
        std::string esp;
        int matId = 0;
        std::cin >> esp >> matId;

        if (matId < 0 || matId >= M) {
            refuses++;
            continue;
        }

        ObjetDessin obj;
        obj.espace = esp;
        obj.matIdx = matId;
        obj.nuanceur = mats[matId].nuanceur;
        obj.couleur = mats[matId].couleur;
        obj.ordreSoumission = static_cast<int>(soumis.size());
        soumis.push_back(obj);
    }

    Compteurs cSansTri = compterChangements(soumis);

    std::vector<ObjetDessin> parMat = soumis;
    std::stable_sort(parMat.begin(), parMat.end(), [](const ObjetDessin& a, const ObjetDessin& b) {
        if (a.espace != b.espace) return a.espace == "MONDE";
        return a.matIdx < b.matIdx;
    });
    Compteurs cMat = compterChangements(parMat);

    std::vector<ObjetDessin> parNuanceur = soumis;
    std::stable_sort(parNuanceur.begin(), parNuanceur.end(), [](const ObjetDessin& a, const ObjetDessin& b) {
        if (a.espace != b.espace) return a.espace == "MONDE";
        if (a.nuanceur != b.nuanceur) return a.nuanceur < b.nuanceur;
        return a.matIdx < b.matIdx;
    });
    Compteurs cNuanceur = compterChangements(parNuanceur);

    std::cout << "REFUSES " << refuses << "\n";
    std::cout << "SANS-TRI MATERIAUX " << cSansTri.materiaux
              << " NUANCEURS " << cSansTri.nuanceurs
              << " TEXTURES " << cSansTri.textures << "\n";
    std::cout << "MATERIAU MATERIAUX " << cMat.materiaux
              << " NUANCEURS " << cMat.nuanceurs
              << " TEXTURES " << cMat.textures << "\n";
    std::cout << "NUANCEUR MATERIAUX " << cNuanceur.materiaux
              << " NUANCEURS " << cNuanceur.nuanceurs
              << " TEXTURES " << cNuanceur.textures << "\n";

    return 0;
}