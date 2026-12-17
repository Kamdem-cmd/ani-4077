#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <utility>

struct Dessin {
    std::string nuanceur;
    std::vector<std::string> uniformes;
};

struct StatsUniformes {
    long long recherches = 0;
    long long cache = 0;
    long long envois = 0;
};

StatsUniformes simuler(const std::map<std::string, std::set<std::string>>& declares,
                       const std::vector<Dessin>& dessins,
                       const std::vector<int>& images,
                       bool conditionnel) {
    StatsUniformes st;
    std::set<std::pair<std::string, std::string>> cacheEmplacements;

    for (int debugActif : images) {
        bool poserRang = (!conditionnel) || (debugActif == 1);

        for (const auto& d : dessins) {
            std::vector<std::string> liste = d.uniformes;
            if (poserRang) {
                liste.push_back("uRang");
            }

            auto itDecl = declares.find(d.nuanceur);
            for (const auto& uNom : liste) {
                auto key = std::make_pair(d.nuanceur, uNom);
                if (cacheEmplacements.find(key) == cacheEmplacements.end()) {
                    cacheEmplacements.insert(key);
                    st.recherches++;
                } else {
                    st.cache++;
                }

                if (itDecl != declares.end() && itDecl->second.count(uNom) > 0) {
                    st.envois++;
                }
            }
        }
    }

    return st;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int S = 0;
    if (!(std::cin >> S)) return 0;

    std::map<std::string, std::set<std::string>> declares;
    for (int i = 0; i < S; ++i) {
        std::string nom;
        int k = 0;
        std::cin >> nom >> k;
        for (int j = 0; j < k; ++j) {
            std::string u;
            std::cin >> u;
            declares[nom].insert(u);
        }
    }

    int N = 0;
    std::cin >> N;
    std::vector<Dessin> dessins(N);
    for (int i = 0; i < N; ++i) {
        int m = 0;
        std::cin >> dessins[i].nuanceur >> m;
        dessins[i].uniformes.resize(m);
        for (int j = 0; j < m; ++j) {
            std::cin >> dessins[i].uniformes[j];
        }
    }

    int F = 0;
    std::cin >> F;
    std::vector<int> images(F);
    for (int i = 0; i < F; ++i) {
        std::cin >> images[i];
    }

    StatsUniformes toujours = simuler(declares, dessins, images, false);
    StatsUniformes cond = simuler(declares, dessins, images, true);

    long long ecoRec = toujours.recherches - cond.recherches;
    long long ecoCache = toujours.cache - cond.cache;
    long long ecoEnvois = toujours.envois - cond.envois;

    std::cout << "TOUJOURS RECHERCHES " << toujours.recherches
              << " CACHE " << toujours.cache
              << " ENVOIS " << toujours.envois << "\n";

    std::cout << "CONDITIONNEL RECHERCHES " << cond.recherches
              << " CACHE " << cond.cache
              << " ENVOIS " << cond.envois << "\n";

    std::cout << "ECONOMIE RECHERCHES " << ecoRec
              << " CACHE " << ecoCache
              << " ENVOIS " << ecoEnvois << "\n";

    return 0;
}