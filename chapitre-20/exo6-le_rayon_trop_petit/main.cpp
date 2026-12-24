#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

struct Plan {
    double a, b, c, d;
};

static bool estDehors(const std::vector<Plan>& plans, double x, double y, double z, double q) {
    for (const auto& p : plans) {
        double dist = p.a * x + p.b * y + p.c * z + p.d;
        if (dist < -q) return true;
    }
    return false;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    double k = 1.0;
    int P = 0;
    if (!(std::cin >> k >> P)) return 0;

    std::vector<Plan> plans(P);
    for (int i = 0; i < P; ++i) {
        double a, b, c, d;
        std::cin >> a >> b >> c >> d;
        double len = std::sqrt(a * a + b * b + c * c);
        plans[i] = {a / len, b / len, c / len, d / len};
    }

    int N = 0;
    std::cin >> N;

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    long long gardes = 0;
    long long elimines = 0;
    long long disparaissent = 0;

    for (int i = 1; i <= N; ++i) {
        double x, y, z, sx, sy, sz, rayon, demi;
        std::cin >> x >> y >> z >> sx >> sy >> sz >> rayon >> demi;

        double maxS = std::max({std::abs(sx), std::abs(sy), std::abs(sz)});
        double R = (rayon / k) * maxS;
        double t = demi * std::sqrt(sx * sx + sy * sy + sz * sz);

        std::string verdict;
        if (!estDehors(plans, x, y, z, R)) {
            verdict = "GARDE";
            gardes++;
        } else if (!estDehors(plans, x, y, z, t)) {
            verdict = "DISPARAIT";
            disparaissent++;
        } else {
            verdict = "ELIMINE";
            elimines++;
        }

        std::cout << i << " " << std::fixed << std::setprecision(3) << R << " " << t << " " << verdict << "\n";
    }

    std::cout << "GARDES " << gardes << " ELIMINES " << elimines << " DISPARAISSENT " << disparaissent << "\n";
    return 0;
}