#include <iostream>
#include <vector>
#include <algorithm>

struct Triplet {
    long long a, b, c;
    bool operator==(const Triplet& o) const {
        return a == o.a && b == o.b && c == o.c;
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    for (int k = 0; k < K; ++k) {
        long long d_in = 0;
        std::cin >> d_in;
        long long d = std::max(1LL, d_in);

        long long n = 6LL * d * d;
        std::vector<Triplet> liste;
        liste.reserve(static_cast<size_t>((d + 1) * (d + 1)));

        long long comparaisons = 0;

        for (long long j = 0; j < d; ++j) {
            for (long long i = 0; i < d; ++i) {
                long long a = j * (d + 1) + i + 1;
                long long b = a + 1;
                long long c = a + d + 1;
                long long e = c + 1;

                long long coins[6] = {a, c, e, a, e, b};
                for (int idx = 0; idx < 6; ++idx) {
                    long long x = coins[idx];
                    Triplet cand{x, x, 1LL};

                    bool trouve = false;
                    for (size_t pos = 0; pos < liste.size(); ++pos) {
                        comparaisons++;
                        if (liste[pos] == cand) {
                            trouve = true;
                            break;
                        }
                    }

                    if (!trouve) {
                        liste.push_back(cand);
                    }
                }
            }
        }

        long long s = static_cast<long long>(liste.size());
        long long rapport = (n > 0) ? (comparaisons / n) : 0LL;

        std::cout << "PLAN " << d
                  << " SOMMETS " << s
                  << " COINS " << n
                  << " LINEAIRE " << comparaisons
                  << " HACHAGE " << n
                  << " RAPPORT " << rapport << "\n";
    }

    return 0;
}