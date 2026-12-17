#include <iostream>
#include <string>
#include <vector>

struct Objet {
    std::string nom;
    std::string espace;
    long long x, y, l, h;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long X0 = 0, Y0 = 0, VX = 0, VY = 0, Z = 100;
    if (!(std::cin >> X0 >> Y0 >> VX >> VY >> Z)) return 0;

    int K = 0;
    std::cin >> K;
    std::vector<long long> instants(K);
    for (int i = 0; i < K; ++i) {
        std::cin >> instants[i];
    }

    int N = 0;
    std::cin >> N;
    std::vector<Objet> objets(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> objets[i].nom >> objets[i].espace >> objets[i].x >> objets[i].y >> objets[i].l >> objets[i].h;
    }

    for (int idx = 0; idx < K; ++idx) {
        long long t = instants[idx];
        long long cx = X0 + VX * t;
        long long cy = Y0 + VY * t;

        std::cout << "T " << t << "\n";

        long long dessines = 0;
        long long evites = 0;

        for (const auto& obj : objets) {
            long long xp = obj.x;
            long long yp = obj.y;
            long long lp = obj.l;
            long long hp = obj.h;

            if (obj.espace == "MONDE") {
                xp = ((obj.x - cx) * Z) / 100LL;
                yp = ((obj.y - cy) * Z) / 100LL;
                lp = (obj.l * Z) / 100LL;
                hp = (obj.h * Z) / 100LL;
            }

            bool visible = (xp + lp > -1000LL) &&
                           (xp - lp < 1000LL) &&
                           (yp + hp > -1000LL) &&
                           (yp - hp < 1000LL);

            std::cout << obj.nom << " " << xp << " " << yp << " " << (visible ? "VISIBLE" : "HORS") << "\n";
            if (visible) {
                dessines++;
            } else {
                evites++;
            }
        }

        std::cout << "DESSINES " << dessines << " EVITES " << evites << "\n";
    }

    return 0;
}