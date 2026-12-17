#include <iostream>
#include <vector>
#include <set>
#include <tuple>
#include <algorithm>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    if (K == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    for (int k = 0; k < K; ++k) {
        long long m_in = 0, p_in = 0;
        std::cin >> m_in >> p_in;

        long long m = std::max(3LL, m_in);
        long long p = std::max(2LL, p_in);

        long long nbSommets = (p + 1) * (m + 1);
        // Point identifie par (type, id) :
        // type 0 = pole nord, type 1 = pole sud, type 2 = anneau j, méridien i mod m
        std::vector<std::tuple<int, long long, long long>> sommetPoint(static_cast<size_t>(nbSommets));
        std::set<std::tuple<int, long long, long long>> pointsDistincts;

        for (long long j = 0; j <= p; ++j) {
            for (long long i = 0; i <= m; ++i) {
                long long sIdx = j * (m + 1) + i;
                std::tuple<int, long long, long long> pt;
                if (j == 0) {
                    pt = std::make_tuple(0, 0LL, 0LL);
                } else if (j == p) {
                    pt = std::make_tuple(1, 0LL, 0LL);
                } else {
                    long long mer = i % m;
                    pt = std::make_tuple(2, j, mer);
                }
                sommetPoint[static_cast<size_t>(sIdx)] = pt;
                pointsDistincts.insert(pt);
            }
        }

        long long nbTriangles = 0;
        long long nbPlats = 0;

        auto estPlat = [&](long long s1, long long s2, long long s3) {
            const auto& p1 = sommetPoint[static_cast<size_t>(s1)];
            const auto& p2 = sommetPoint[static_cast<size_t>(s2)];
            const auto& p3 = sommetPoint[static_cast<size_t>(s3)];
            return (p1 == p2) || (p2 == p3) || (p1 == p3);
        };

        for (long long j = 0; j < p; ++j) {
            for (long long i = 0; i < m; ++i) {
                long long a = j * (m + 1) + i;
                long long b = a + m + 1;

                nbTriangles++;
                if (estPlat(a, b, b + 1)) nbPlats++;

                nbTriangles++;
                if (estPlat(a, b + 1, a + 1)) nbPlats++;
            }
        }

        std::cout << "SPHERE " << m << " " << p
                  << " SOMMETS " << nbSommets
                  << " POSITIONS " << pointsDistincts.size()
                  << " TRIANGLES " << nbTriangles
                  << " PLATS " << nbPlats << "\n";
    }

    return 0;
}