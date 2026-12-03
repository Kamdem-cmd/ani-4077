#include <iostream>
#include <string>
#include <map>
#include <utility>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int C = 0;
    if (!(std::cin >> C)) return 0;

    std::map<std::string, int> cibleId;
    std::map<std::string, std::pair<int, int>> cibleTaille;

    for (int i = 1; i <= C; ++i) {
        std::string nom;
        int L = 0, H = 0;
        std::cin >> nom >> L >> H;
        cibleId[nom] = i;
        cibleTaille[nom] = {L, H};
    }

    int P = 0;
    std::cin >> P;

    int cacheCible = 0;
    int cacheProg = 0;
    int cacheTex = 0;
    int cacheTab = 0;

    long long totalDessins = 0;
    long long demandees = 0;
    long long emises = 0;

    for (int k = 1; k <= P; ++k) {
        std::string kw, dest;
        int L = 0, H = 0, EC = 0, EP = 0, D = 0;
        std::cin >> kw >> dest >> L >> H >> EC >> EP >> D;

        bool isFenetre = (dest == "FENETRE");
        bool isCibleValide = isFenetre || (cibleId.count(dest) > 0);

        if (!isCibleValide) {
            // Lire et refuser les D dessins
            for (int d = 0; d < D; ++d) {
                int prog = 0, tex = 0;
                std::cin >> prog >> tex;
            }
            std::cout << "PASSE " << k << " " << dest << " IGNOREE\n";
            continue;
        }

        int vpW = L;
        int vpH = H;

        if (isFenetre) {
            demandees++;
            if (cacheCible != 0) {
                cacheCible = 0;
                emises++;
            }
        } else {
            vpW = cibleTaille[dest].first;
            vpH = cibleTaille[dest].second;
            demandees++;
            emises++; // Toujours émise pour une cible
            cacheCible = cibleId[dest];
        }

        std::cout << "PASSE " << k << " " << dest << " VIEWPORT " << vpW << " " << vpH << " EFFACE";
        if (EC == 0 && EP == 0) {
            std::cout << " RIEN";
        } else {
            if (EC == 1) std::cout << " COULEUR";
            if (EP == 1) std::cout << " PROFONDEUR";
        }
        std::cout << "\n";

        for (int d = 0; d < D; ++d) {
            int prog = 0, tex = 0;
            std::cin >> prog >> tex;

            totalDessins++;
            demandees += 3;

            if (prog != cacheProg) {
                cacheProg = prog;
                emises++;
            }
            if (tex != cacheTex) {
                cacheTex = tex;
                emises++;
            }
            if (1 != cacheTab) {
                cacheTab = 1;
                emises++;
            }
        }
    }

    std::cout << "DESSINS " << totalDessins << "\n";
    std::cout << "DEMANDEES " << demandees << "\n";
    std::cout << "EMISES " << emises << "\n";

    return 0;
}