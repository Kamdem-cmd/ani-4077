#include <iostream>
#include <vector>
#include <set>
#include <cmath>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N) || N <= 0) return 0;

    std::vector<std::vector<int>> carte(N, std::vector<int>(N, 0));
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            std::cin >> carte[r][c];
        }
    }

    int b = 0, F = 0;
    std::cin >> b >> F;

    std::set<int> intermediaires;

    for (int k = 0; k < F; ++k) {
        double x = 0.0, y = 0.0;
        int z = 0;
        std::cin >> x >> y >> z;

        if (z > 1000 || x < 0.0 || x > 1.0 || y < 0.0 || y > 1.0) {
            std::cout << k << " HORS\n";
            continue;
        }

        int col0 = static_cast<int>(std::floor(x * N));
        int row0 = static_cast<int>(std::floor(y * N));
        col0 = std::clamp(col0, 0, N - 1);
        row0 = std::clamp(row0, 0, N - 1);

        int seuil = z - b;
        int seul = (seuil > carte[row0][col0]) ? 1 : 0;

        int filtre = 0;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                int rr = std::clamp(row0 + dr, 0, N - 1);
                int cc = std::clamp(col0 + dc, 0, N - 1);
                if (seuil > carte[rr][cc]) {
                    filtre++;
                }
            }
        }

        if (filtre > 0 && filtre < 9) {
            intermediaires.insert(filtre);
        }

        std::cout << k << " SEUL " << seul << " FILTRE " << filtre << "/9\n";
    }

    std::cout << "INTERMEDIAIRES " << intermediaires.size() << "\n";
    return 0;
}