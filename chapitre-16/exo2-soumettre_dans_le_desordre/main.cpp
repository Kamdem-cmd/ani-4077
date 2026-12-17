#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Objet {
    std::string nom;
    std::string espace;
    long long nuanceur;
    long long texture;
    int x0;
    int x1;
    int couleur;
    int ordreEntree;
};

void dessinerRangee(int W, const std::vector<Objet>& liste, bool trier,
                    std::vector<int>& outCouleurs, std::vector<std::string>& outDernierEspace) {
    std::vector<Objet> seq = liste;
    if (trier) {
        std::stable_sort(seq.begin(), seq.end(), [](const Objet& a, const Objet& b) {
            if (a.espace != b.espace) {
                return a.espace == "MONDE";
            }
            if (a.nuanceur != b.nuanceur) {
                return a.nuanceur < b.nuanceur;
            }
            return a.texture < b.texture;
        });
    }

    outCouleurs.assign(W, 0);
    outDernierEspace.assign(W, "AUCUN");

    for (const auto& obj : seq) {
        for (int x = obj.x0; x <= obj.x1; ++x) {
            outCouleurs[x] = obj.couleur;
            outDernierEspace[x] = obj.espace;
        }
    }
}

void printRangee(const std::string& label, const std::vector<int>& cols) {
    std::cout << label;
    for (int c : cols) {
        std::cout << " " << c;
    }
    std::cout << "\n";
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int W = 0, N = 0;
    if (!(std::cin >> W >> N)) return 0;

    std::vector<Objet> donne(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> donne[i].nom >> donne[i].espace >> donne[i].nuanceur >> donne[i].texture
                 >> donne[i].x0 >> donne[i].x1 >> donne[i].couleur;
        donne[i].ordreEntree = i;
    }

    std::vector<Objet> avant;
    for (const auto& o : donne) {
        if (o.espace == "INTERFACE") avant.push_back(o);
    }
    for (const auto& o : donne) {
        if (o.espace == "MONDE") avant.push_back(o);
    }

    std::vector<int> colActifDonne, colActifAvant, colInactifDonne, colInactifAvant;
    std::vector<std::string> espDummy, espInactifAvant;

    dessinerRangee(W, donne, true, colActifDonne, espDummy);
    dessinerRangee(W, avant, true, colActifAvant, espDummy);
    dessinerRangee(W, donne, false, colInactifDonne, espDummy);
    dessinerRangee(W, avant, false, colInactifAvant, espInactifAvant);

    printRangee("ACTIF DONNE", colActifDonne);
    printRangee("ACTIF AVANT", colActifAvant);
    printRangee("INACTIF DONNE", colInactifDonne);
    printRangee("INACTIF AVANT", colInactifAvant);

    bool changeAvecTri = (colActifDonne != colActifAvant);
    bool changeSansTri = (colInactifDonne != colInactifAvant);

    std::cout << "CHANGE AVEC TRI " << (changeAvecTri ? "OUI" : "NON") << "\n";
    std::cout << "CHANGE SANS TRI " << (changeSansTri ? "OUI" : "NON") << "\n";

    std::vector<bool> couvertInterface(W, false);
    for (const auto& o : donne) {
        if (o.espace == "INTERFACE") {
            for (int x = o.x0; x <= o.x1; ++x) {
                couvertInterface[x] = true;
            }
        }
    }

    int interfaceCachee = 0;
    for (int x = 0; x < W; ++x) {
        if (couvertInterface[x] && espInactifAvant[x] == "MONDE") {
            interfaceCachee++;
        }
    }

    std::cout << "INTERFACE CACHEE " << interfaceCachee << "\n";

    return 0;
}