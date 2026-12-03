#include <iostream>
#include <string>
#include <vector>

struct Fragment {
    int pixel;
    int z;
    int couleur;
};

struct ResultatReglage {
    std::string nom;
    std::vector<int> couleurs;
    std::vector<int> profondeurs;
};

ResultatReglage simuler(const std::string& nom, int mode, int N, int Z0, const std::vector<Fragment>& frags) {
    ResultatReglage res;
    res.nom = nom;
    res.couleurs.assign(N, 0);
    res.profondeurs.assign(N, Z0);

    for (const auto& f : frags) {
        int s = res.profondeurs[f.pixel];
        if (mode == 0) { // SANSTEST
            res.couleurs[f.pixel] = f.couleur;
        } else {
            bool passe = false;
            if (mode == 1) passe = (f.z < s);       // PLUSPROCHE
            else if (mode == 2) passe = (f.z <= s); // PLUSPROCHEOUEGAL
            else if (mode == 3) passe = (f.z > s);  // PLUSLOIN
            else if (mode == 4) passe = true;       // TOUJOURS
            else if (mode == 5) passe = false;      // JAMAIS

            if (passe) {
                res.couleurs[f.pixel] = f.couleur;
                res.profondeurs[f.pixel] = f.z;
            }
        }
    }
    return res;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0, Z0 = 0, F = 0;
    if (!(std::cin >> N >> Z0 >> F)) return 0;

    std::vector<Fragment> frags(F);
    for (int i = 0; i < F; ++i) {
        std::cin >> frags[i].pixel >> frags[i].z >> frags[i].couleur;
    }

    const std::string noms[6] = {
        "SANSTEST", "PLUSPROCHE", "PLUSPROCHEOUEGAL", "PLUSLOIN", "TOUJOURS", "JAMAIS"
    };

    std::vector<ResultatReglage> resultats(6);
    for (int m = 0; m < 6; ++m) {
        resultats[m] = simuler(noms[m], m, N, Z0, frags);
        std::cout << resultats[m].nom << " COULEURS";
        for (int c : resultats[m].couleurs) std::cout << " " << c;
        std::cout << " PROFONDEURS";
        for (int z : resultats[m].profondeurs) std::cout << " " << z;
        std::cout << "\n";
    }

    std::vector<std::string> memesCouleurs;
    std::vector<std::string> memesTampons;

    for (int m = 1; m < 6; ++m) {
        if (resultats[m].couleurs == resultats[0].couleurs) {
            memesCouleurs.push_back(resultats[m].nom);
            if (resultats[m].profondeurs == resultats[0].profondeurs) {
                memesTampons.push_back(resultats[m].nom);
            }
        }
    }

    std::cout << "MEMES COULEURS";
    if (memesCouleurs.empty()) {
        std::cout << " AUCUNE";
    } else {
        for (const auto& name : memesCouleurs) std::cout << " " << name;
    }
    std::cout << "\n";

    std::cout << "MEMES TAMPONS";
    if (memesTampons.empty()) {
        std::cout << " AUCUNE";
    } else {
        for (const auto& name : memesTampons) std::cout << " " << name;
    }
    std::cout << "\n";

    return 0;
}