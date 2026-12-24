#include <iostream>
#include <vector>
#include <map>
#include <cmath>

struct Boite {
    double x0, z0, x1, z1, h;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    double e = 0.0, H = 0.0;
    int B = 0;
    if (!(std::cin >> N >> e >> H >> B)) return 0;

    std::vector<Boite> boites(B);
    for (int i = 0; i < B; ++i) {
        std::cin >> boites[i].x0 >> boites[i].z0 >> boites[i].x1 >> boites[i].z1 >> boites[i].h;
    }

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<bool> vue(B, false);
    std::map<int, long long> niveaux;
    double pas = (2.0 * e) / static_cast<double>(N);

    for (int j = 0; j < N; ++j) {
        double z = -e + (static_cast<double>(j) + 0.5) * pas;
        std::string ligne;
        ligne.reserve(N);

        for (int i = 0; i < N; ++i) {
            double x = -e + (static_cast<double>(i) + 0.5) * pas;

            double bestH = 0.0;
            int bestIdx = -1;

            for (int b = 0; b < B; ++b) {
                const Boite& box = boites[b];
                if (box.h >= H) continue;
                if (x >= box.x0 && x <= box.x1 && z >= box.z0 && z <= box.z1) {
                    if (box.h > bestH) {
                        bestH = box.h;
                        bestIdx = b;
                    }
                }
            }

            if (bestIdx != -1) {
                vue[bestIdx] = true;
            }

            double d = (H - bestH) / H;
            int g = static_cast<int>(std::floor(d * 9.0 + 0.5));
            ligne.push_back(static_cast<char>('0' + g));
            niveaux[g]++;
        }

        std::cout << ligne << "\n";
    }

    std::cout << "NIVEAUX";
    for (const auto& kv : niveaux) {
        std::cout << " " << kv.first << ":" << kv.second;
    }
    std::cout << "\n";

    long long vus = 0;
    for (bool flag : vue) {
        if (flag) vus++;
    }
    std::cout << "OBJETS VUS " << vus << " SUR " << B << "\n";
    return 0;
}