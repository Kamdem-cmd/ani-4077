#include <iostream>
#include <string>
#include <vector>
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
        long long m_in = 0;
        std::string mode;
        std::cin >> m_in >> mode;

        long long m = std::max(3LL, m_in);

        // m points cercle bas + m points cercle haut + 2 centres = 2m + 2 points distincts
        long long nbPoints = 2 * m + 2;
        std::vector<long long> counts(static_cast<size_t>(nbPoints), 0);

        auto ptBas = [&](long long idx) -> long long {
            long long r = ((idx % m) + m) % m;
            return r;
        };
        auto ptHaut = [&](long long idx) -> long long {
            long long r = ((idx % m) + m) % m;
            return m + r;
        };
        long long centreBas = 2 * m;
        long long centreHaut = 2 * m + 1;

        long long sommetsCote = 0;
        if (mode == "LISSE") {
            sommetsCote = 2 * (m + 1);
            for (long long i = 0; i <= m; ++i) {
                counts[static_cast<size_t>(ptBas(i))]++;
                counts[static_cast<size_t>(ptHaut(i))]++;
            }
        } else {
            sommetsCote = 4 * m;
            for (long long i = 0; i < m; ++i) {
                counts[static_cast<size_t>(ptBas(i))]++;
                counts[static_cast<size_t>(ptBas(i + 1))]++;
                counts[static_cast<size_t>(ptHaut(i))]++;
                counts[static_cast<size_t>(ptHaut(i + 1))]++;
            }
        }

        long long sommetsCouvercles = 2 * (1 + m);
        counts[static_cast<size_t>(centreBas)]++;
        counts[static_cast<size_t>(centreHaut)]++;
        for (long long i = 0; i < m; ++i) {
            counts[static_cast<size_t>(ptBas(i))]++;
            counts[static_cast<size_t>(ptHaut(i))]++;
        }

        long long totalSommets = sommetsCote + sommetsCouvercles;

        long long doubles = 0;
        long long triples = 0;
        for (long long c : counts) {
            if (c == 2) doubles++;
            else if (c == 3) triples++;
        }

        long long totalTriangles = 4 * m;
        long long totalOctets = totalSommets * 44LL + totalTriangles * 6LL;

        std::cout << "CYLINDRE " << m << " " << mode
                  << " SOMMETS " << totalSommets
                  << " POSITIONS " << nbPoints
                  << " DOUBLES " << doubles
                  << " TRIPLES " << triples
                  << " TRIANGLES " << totalTriangles
                  << " OCTETS " << totalOctets << "\n";
    }

    return 0;
}