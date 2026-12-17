#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    enum Etat { REPOS, IMAGE, SCENE };
    Etat etat = REPOS;

    long long soumis = 0;
    long long dessines = 0;
    long long refuses = 0;
    long long fileAttente = 0;
    long long refusTotal = 0;
    int imageNum = 0;

    auto refuser = [&]() {
        refuses++;
        refusTotal++;
    };

    auto finirImage = [&]() {
        imageNum++;
        long long perdus = soumis - dessines;
        std::cout << "IMAGE " << imageNum
                  << " SOUMIS " << soumis
                  << " DESSINES " << dessines
                  << " REFUSES " << refuses
                  << " PERDUS " << perdus << "\n";
        etat = REPOS;
    };

    for (int i = 0; i < K; ++i) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "NOUVELLE") {
            if (etat != REPOS) {
                finirImage();
            }
            soumis = 0;
            dessines = 0;
            refuses = 0;
            fileAttente = 0;
            etat = IMAGE;
        } else if (cmd == "SCENE") {
            if (etat != IMAGE) {
                refuser();
            } else {
                etat = SCENE;
            }
        } else if (cmd == "SOUMETTRE") {
            std::string nom, poignee;
            std::cin >> nom >> poignee;
            if (etat != SCENE || poignee == "NULLE") {
                refuser();
            } else {
                fileAttente++;
                soumis++;
            }
        } else if (cmd == "VIDER") {
            if (etat != SCENE) {
                refuser();
            } else {
                dessines += fileAttente;
                fileAttente = 0;
            }
        } else if (cmd == "FINIR") {
            if (etat == REPOS) {
                refuser();
            } else {
                finirImage();
            }
        }
    }

    std::cout << "RAPPORT SOUMIS " << soumis
              << " DESSINES " << dessines
              << " REFUSES " << refuses << "\n";

    std::string etatStr = "REPOS";
    if (etat == IMAGE) etatStr = "IMAGE";
    else if (etat == SCENE) etatStr = "SCENE";
    std::cout << "ETAT " << etatStr << "\n";
    std::cout << "REFUS TOTAL " << refusTotal << "\n";

    return 0;
}