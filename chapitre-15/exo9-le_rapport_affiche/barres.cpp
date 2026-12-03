#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    const std::string noms[7] = {
        "SOUMIS", "DESSINES", "REFUSES", "DEMANDEES", "EMISES", "NUANCEUR", "TEXTURE"
    };

    long long vals[7] = {0};
    long long M = 0;

    for (int i = 0; i < 7; ++i) {
        if (!(std::cin >> vals[i])) return 0;
        if (vals[i] > M) M = vals[i];
    }

    long long W = 0;
    std::cin >> W;

    std::cout << "ECHELLE " << M << "\n";

    for (int i = 0; i < 7; ++i) {
        long long len = 0;
        if (M > 0 && vals[i] > 0) {
            len = (vals[i] * W) / M;
            if (len == 0) {
                len = 1;
            }
        }
        std::cout << noms[i] << " " << len << "\n";
    }

    std::cout << "ALERTE " << (vals[2] > 0 ? "OUI" : "NON") << "\n";

    return 0;
}