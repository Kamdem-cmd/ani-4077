#include <iostream>
#include <string>
#include <vector>
#include <map>

struct Champ {
    std::string nom;
    int nbFlottants;
    int debutFlottant;
    int decalageOctets;
};

struct Appel {
    int taille;
    std::string champ;
};

struct EntreeNuanceur {
    int emplacement;
    std::string nom;
    int composantes;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int C = 0;
    if (!(std::cin >> C)) return 0;

    std::vector<Champ> champs(C);
    std::map<std::string, int> champIndex;
    int totalFlottants = 0;

    for (int i = 0; i < C; ++i) {
        std::cin >> champs[i].nom >> champs[i].nbFlottants;
        champs[i].debutFlottant = totalFlottants;
        champs[i].decalageOctets = totalFlottants * 4;
        champIndex[champs[i].nom] = i;
        totalFlottants += champs[i].nbFlottants;
    }

    int pas = totalFlottants * 4;

    int A = 0;
    std::cin >> A;
    std::map<int, Appel> appelsParEmplacement;
    for (int i = 0; i < A; ++i) {
        int emp, taille;
        std::string nomChamp;
        std::cin >> emp >> taille >> nomChamp;
        appelsParEmplacement[emp] = {taille, nomChamp};
    }

    int S = 0;
    std::cin >> S;
    std::vector<EntreeNuanceur> entrees(S);
    for (int i = 0; i < S; ++i) {
        std::cin >> entrees[i].emplacement >> entrees[i].nom >> entrees[i].composantes;
    }

    std::cout << "PAS " << pas << "\n";
    for (const auto& ch : champs) {
        std::cout << ch.nom << " DECALAGE " << ch.decalageOctets << "\n";
    }

    long long justes = 0;
    long long fautes = 0;

    for (const auto& ent : entrees) {
        auto it = appelsParEmplacement.find(ent.emplacement);
        if (it == appelsParEmplacement.end()) {
            std::cout << ent.nom << " LIT CONSTANTE\n";
            fautes++;
            continue;
        }

        const Appel& ap = it->second;
        int cIdx = champIndex[ap.champ];
        const Champ& ch = champs[cIdx];

        std::cout << ent.nom << " LIT";
        for (int k = 0; k < ent.composantes; ++k) {
            std::cout << " ";
            if (k < ap.taille) {
                int fltIdx = ch.debutFlottant + k;
                if (fltIdx >= totalFlottants) {
                    std::cout << "SUIVANT";
                } else {
                    std::cout << ap.champ << "." << k;
                }
            } else {
                std::cout << ((k == 3) ? "1" : "0");
            }
        }
        std::cout << "\n";

        if (ap.taille == ent.composantes && ch.nbFlottants == ent.composantes) {
            justes++;
        } else {
            fautes++;
        }
    }

    std::cout << "JUSTES " << justes << " FAUTES " << fautes << "\n";

    return 0;
}