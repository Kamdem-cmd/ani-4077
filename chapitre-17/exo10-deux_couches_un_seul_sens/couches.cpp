#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

std::string extraireCouche(const std::string& chemin) {
    size_t pos = chemin.find('/');
    if (pos == std::string::npos) return chemin;
    return chemin.substr(0, pos);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int F = 0;
    if (!(std::cin >> F)) return 0;

    struct FichierEntree {
        std::string chemin;
        std::string couche;
        std::vector<std::string> includes;
    };

    std::vector<FichierEntree> fichiers(F);
    std::set<std::string> fichiersProjet;
    std::vector<std::string> couchesOrdre;
    std::map<std::string, int> coucheIdx;

    for (int i = 0; i < F; ++i) {
        int k = 0;
        std::cin >> fichiers[i].chemin >> k;
        fichiers[i].couche = extraireCouche(fichiers[i].chemin);
        fichiersProjet.insert(fichiers[i].chemin);

        if (coucheIdx.find(fichiers[i].couche) == coucheIdx.end()) {
            coucheIdx[fichiers[i].couche] = static_cast<int>(couchesOrdre.size());
            couchesOrdre.push_back(fichiers[i].couche);
        }

        fichiers[i].includes.resize(k);
        for (int j = 0; j < k; ++j) {
            std::cin >> fichiers[i].includes[j];
        }
    }

    int nbCouches = static_cast<int>(couchesOrdre.size());
    std::vector<std::set<int>> deps(nbCouches);
    long long croisements = 0;

    for (int i = 0; i < F; ++i) {
        int cSrc = coucheIdx[fichiers[i].couche];
        for (const auto& inc : fichiers[i].includes) {
            if (fichiersProjet.count(inc) == 0) {
                continue; // Ignorer les fichiers extérieurs au projet
            }
            std::string dstCouche = extraireCouche(inc);
            int cDst = coucheIdx[dstCouche];
            if (cSrc != cDst) {
                croisements++;
                deps[cSrc].insert(cDst);
            }
        }
    }

    std::vector<std::string> seules;

    for (int i = 0; i < nbCouches; ++i) {
        std::cout << couchesOrdre[i] << " DEPEND DE";
        if (deps[i].empty()) {
            std::cout << " AUCUNE";
            seules.push_back(couchesOrdre[i]);
        } else {
            for (int d : deps[i]) {
                std::cout << " " << couchesOrdre[d];
            }
        }
        std::cout << "\n";
    }

    std::cout << "SEULES";
    if (seules.empty()) {
        std::cout << " AUCUNE";
    } else {
        for (const auto& s : seules) {
            std::cout << " " << s;
        }
    }
    std::cout << "\n";

    // Détection d'un cycle : une couche peut-elle s'atteindre elle-même en >= 1 pas ?
    bool cycle = false;
    for (int start = 0; start < nbCouches && !cycle; ++start) {
        std::vector<bool> visited(nbCouches, false);
        std::vector<int> stack;
        for (int nxt : deps[start]) {
            if (!visited[nxt]) {
                visited[nxt] = true;
                stack.push_back(nxt);
            }
        }
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            if (u == start) {
                cycle = true;
                break;
            }
            for (int v : deps[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    stack.push_back(v);
                }
            }
        }
    }

    std::cout << "SENS UNIQUE " << (cycle ? "NON" : "OUI") << "\n";
    std::cout << "CROISEMENTS " << croisements << "\n";

    return 0;
}