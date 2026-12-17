#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    int tableau[4] = {0, 0, 0, 0};
    int scalaire = 0;
    int reelScalaire[4] = {0, 0, 0, 0};

    long long totalTableau = 0;
    long long totalScalaire = 0;
    long long totalFausses = 0;

    for (int k = 1; k <= K; ++k) {
        int req[4];
        std::cin >> req[0] >> req[1] >> req[2] >> req[3];

        long long emTab = 0;
        long long emScal = 0;

        for (int u = 0; u < 4; ++u) {
            int tex = req[u];
            if (tex == 0) continue;

            if (tableau[u] != tex) {
                tableau[u] = tex;
                emTab++;
            }

            if (scalaire != tex) {
                scalaire = tex;
                reelScalaire[u] = tex;
                emScal++;
            }
        }

        totalTableau += emTab;
        totalScalaire += emScal;

        std::cout << "DESSIN " << k << " TABLEAU " << emTab << " SCALAIRE " << emScal << "\n";

        for (int u = 0; u < 4; ++u) {
            int tex = req[u];
            if (tex == 0) continue;
            if (reelScalaire[u] != tex) {
                std::cout << "UNITE " << u << " LIT " << reelScalaire[u] << " AU LIEU DE " << tex << "\n";
                totalFausses++;
            }
        }
    }

    std::cout << "EMISES TABLEAU " << totalTableau << " SCALAIRE " << totalScalaire << "\n";
    std::cout << "FAUSSES " << totalFausses << "\n";

    return 0;
}