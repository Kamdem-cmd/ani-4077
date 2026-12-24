#include <iostream>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<int> parent(N, -1);
    for (int i = 0; i < N; ++i) {
        std::cin >> parent[i];
    }

    int F = 0;
    std::cin >> F;

    std::vector<bool> dirty(N, true);
    long long totalRecalcules = 0;

    for (int f = 1; f <= F; ++f) {
        int k = 0;
        std::cin >> k;

        long long examines = 0;
        for (int m = 0; m < k; ++m) {
            int idx = 0;
            std::cin >> idx;
            dirty[idx] = true;
            for (int j = idx + 1; j < N; ++j) {
                examines++;
                int p = parent[j];
                if (p >= 0 && dirty[p]) {
                    dirty[j] = true;
                }
            }
        }

        long long recalcules = 0;
        for (int i = 0; i < N; ++i) {
            if (dirty[i]) {
                recalcules++;
                dirty[i] = false;
            }
        }

        totalRecalcules += recalcules;
        std::cout << "IMAGE " << f << " RECALCULES " << recalcules << " EXAMINES " << examines << "\n";
    }

    long long sansDrapeau = static_cast<long long>(N) * static_cast<long long>(F);
    std::cout << "TOTAL " << totalRecalcules << " SANS-DRAPEAU " << sansDrapeau << "\n";
    return 0;
}