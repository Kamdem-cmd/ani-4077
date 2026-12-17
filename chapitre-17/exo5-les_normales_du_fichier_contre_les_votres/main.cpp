#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

struct PlanStats {
    long long d;
    long long sommets;
    long long triangles;
    long long octets;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int K = 0;
    if (!(std::cin >> K)) return 0;

    if (K == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<PlanStats> plans;
    plans.reserve(static_cast<size_t>(K));

    for (int k = 0; k < K; ++k) {
        long long d_in = 0;
        std::cin >> d_in;
        long long d = std::max(1LL, d_in);

        long long s = (d + 1) * (d + 1);
        long long t = 2 * d * d;
        long long o = s * 44LL + t * 6LL;

        plans.push_back({d, s, t, o});

        std::cout << "PLAN " << d
                  << " SOMMETS " << s
                  << " TRIANGLES " << t
                  << " OCTETS " << o;

        long long lastIdx = s - 1;
        if (lastIdx > 65535LL) {
            long long r = lastIdx % 65536LL;
            std::cout << " INDEX DEBORDE " << r << "\n";
        } else {
            std::cout << " INDEX OK\n";
        }
    }

    const PlanStats& premier = plans.front();
    const PlanStats& dernier = plans.back();

    long long crSommets = (premier.sommets > 0) ? (dernier.sommets * 100LL) / premier.sommets : 0;
    long long crTriangles = (premier.triangles > 0) ? (dernier.triangles * 100LL) / premier.triangles : 0;
    long long crOctets = (premier.octets > 0) ? (dernier.octets * 100LL) / premier.octets : 0;

    std::cout << "CROISSANCE SOMMETS " << crSommets
              << " TRIANGLES " << crTriangles
              << " OCTETS " << crOctets << "\n";

    std::string plusRapide = "SOMMETS";
    long long bestCr = crSommets;
    if (crTriangles > bestCr) {
        bestCr = crTriangles;
        plusRapide = "TRIANGLES";
    }
    if (crOctets > bestCr) {
        bestCr = crOctets;
        plusRapide = "OCTETS";
    }

    std::cout << "PLUS RAPIDE " << plusRapide << "\n";

    return 0;
}