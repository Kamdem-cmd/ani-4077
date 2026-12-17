#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Objet {
    std::string nom;
    std::string espace;
    int nuanceur;
    int texture;
};

void trierStable(std::vector<Objet>& seq) {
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

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    std::vector<Objet> file;
    std::vector<Objet> tousLesObjets;
    std::vector<Objet> tousDessines;

    int cacheProg = 0;
    int cacheTex = 0;
    int cacheTab = 0;
    long long emises = 0;
    int vidageNum = 0;

    for (int i = 0; i < K; ++i) {
        std::string cmd;
        std::cin >> cmd;
        if (cmd == "SOUMETTRE") {
            Objet o;
            std::cin >> o.nom >> o.espace >> o.nuanceur >> o.texture;
            file.push_back(o);
            tousLesObjets.push_back(o);
        } else if (cmd == "VIDER") {
            vidageNum++;
            trierStable(file);
            std::cout << "VIDAGE " << vidageNum;
            if (file.empty()) {
                std::cout << " AUCUN";
            } else {
                for (const auto& o : file) {
                    std::cout << " " << o.nom;
                    tousDessines.push_back(o);
                    if (o.nuanceur != cacheProg) {
                        cacheProg = o.nuanceur;
                        emises++;
                    }
                    if (o.texture != cacheTex) {
                        cacheTex = o.texture;
                        emises++;
                    }
                    if (1 != cacheTab) {
                        cacheTab = 1;
                        emises++;
                    }
                }
            }
            std::cout << "\n";
            file.clear();
        }
    }

    // Un seul vidage sur tous les objets soumis avec un cache neuf
    trierStable(tousLesObjets);
    int uProg = 0, uTex = 0, uTab = 0;
    long long unSeulVidageEmises = 0;
    for (const auto& o : tousLesObjets) {
        if (o.nuanceur != uProg) {
            uProg = o.nuanceur;
            unSeulVidageEmises++;
        }
        if (o.texture != uTex) {
            uTex = o.texture;
            unSeulVidageEmises++;
        }
        if (1 != uTab) {
            uTab = 1;
            unSeulVidageEmises++;
        }
    }

    long long oublies = static_cast<long long>(file.size());

    bool vuInterface = false;
    long long interfaceAvantMonde = 0;
    for (const auto& o : tousDessines) {
        if (o.espace == "INTERFACE") {
            vuInterface = true;
        } else if (o.espace == "MONDE" && vuInterface) {
            interfaceAvantMonde++;
        }
    }

    std::cout << "EMISES " << emises << "\n";
    std::cout << "UN SEUL VIDAGE EMISES " << unSeulVidageEmises << "\n";
    std::cout << "OUBLIES " << oublies << "\n";
    std::cout << "INTERFACE AVANT MONDE " << interfaceAvantMonde << "\n";

    return 0;
}