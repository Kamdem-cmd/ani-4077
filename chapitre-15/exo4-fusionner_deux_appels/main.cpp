#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>

struct Objet {
    std::string nom;
    std::string espace;
    int nuanceur;
    int texture;
};

struct StatsLiaison {
    long long demandees = 0;
    long long emises = 0;
    long long programmes = 0;
    long long textures = 0;
};

StatsLiaison compterLiaisons(int N, const std::vector<Objet>& seq) {
    StatsLiaison st;
    st.demandees = 1LL + 3LL * N;

    int cacheProg = 0;
    int cacheTex = 0;
    int cacheTab = 0;

    for (const auto& obj : seq) {
        if (obj.nuanceur != cacheProg) {
            cacheProg = obj.nuanceur;
            st.programmes++;
            st.emises++;
        }
        if (obj.texture != cacheTex) {
            cacheTex = obj.texture;
            st.textures++;
            st.emises++;
        }
        if (1 != cacheTab) {
            cacheTab = 1;
            st.emises++;
        }
    }
    return st;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<Objet> objets(N);
    std::set<int> distinctProg;
    std::set<int> distinctTex;

    for (int i = 0; i < N; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].nuanceur >> objets[i].texture;
        distinctProg.insert(objets[i].nuanceur);
        distinctTex.insert(objets[i].texture);
    }

    StatsLiaison immediat = compterLiaisons(N, objets);

    std::vector<Objet> differe = objets;
    std::stable_sort(differe.begin(), differe.end(), [](const Objet& a, const Objet& b) {
        if (a.espace != b.espace) {
            return a.espace == "MONDE";
        }
        if (a.nuanceur != b.nuanceur) {
            return a.nuanceur < b.nuanceur;
        }
        return a.texture < b.texture;
    });
    StatsLiaison stDiffere = compterLiaisons(N, differe);

    long long nbDistinctProg = static_cast<long long>(distinctProg.size());
    long long nbDistinctTex = static_cast<long long>(distinctTex.size());
    bool plancherAtteint = (stDiffere.programmes == nbDistinctProg && stDiffere.textures == nbDistinctTex);

    bool vuInterface = false;
    long long interfaceAvantMonde = 0;
    for (const auto& o : objets) {
        if (o.espace == "INTERFACE") {
            vuInterface = true;
        } else if (o.espace == "MONDE" && vuInterface) {
            interfaceAvantMonde++;
        }
    }

    std::cout << "IMMEDIAT DEMANDEES " << immediat.demandees
              << " EMISES " << immediat.emises
              << " PROGRAMMES " << immediat.programmes
              << " TEXTURES " << immediat.textures << "\n";

    std::cout << "DIFFERE DEMANDEES " << stDiffere.demandees
              << " EMISES " << stDiffere.emises
              << " PROGRAMMES " << stDiffere.programmes
              << " TEXTURES " << stDiffere.textures << "\n";

    std::cout << "DISTINCTS PROGRAMMES " << nbDistinctProg
              << " TEXTURES " << nbDistinctTex << "\n";

    std::cout << "PLANCHER ATTEINT " << (plancherAtteint ? "OUI" : "NON") << "\n";
    std::cout << "INTERFACE AVANT MONDE " << interfaceAvantMonde << "\n";

    return 0;
}