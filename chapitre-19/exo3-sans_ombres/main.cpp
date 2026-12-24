#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int A = 0, C = 0, S = 0, M = 0, N = 0;
    if (!(std::cin >> A >> C >> S >> M >> N)) return 0;

    long long soumis = 0;
    long long refuses = 0;
    long long dessinsOmbre = 0;
    long long dessinsEcran = 0;
    long long inconnus = 0;
    long long fantomes = 0;

    bool passeOmbre = (A == 1 && C == 1 && S == 1);
    long long passes = passeOmbre ? 2 : 1;

    for (int i = 0; i < N; ++i) {
        std::string espace;
        int maillage = 0, materiau = 0;
        std::cin >> espace >> maillage >> materiau;

        if (maillage == 0 || materiau == -1) {
            refuses++;
            continue;
        }

        soumis++;

        bool dansOmbre = (passeOmbre && espace == "MONDE");
        if (dansOmbre) {
            dessinsOmbre++;
        }

        bool dansEcran = false;
        if (materiau >= M) {
            inconnus++;
        } else {
            dessinsEcran++;
            dansEcran = true;
        }

        if (dansOmbre && !dansEcran) {
            fantomes++;
        }
    }

    std::cout << "SOUMIS " << soumis << " REFUSES " << refuses << "\n";
    std::cout << "PASSES " << passes << "\n";
    std::cout << "DESSINS OMBRE " << dessinsOmbre << "\n";
    std::cout << "DESSINS ECRAN " << dessinsEcran << " INCONNUS " << inconnus << "\n";
    std::cout << "FANTOMES " << fantomes << "\n";
    return 0;
}