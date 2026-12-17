#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long m = 0, p = 0, L = 0, S = 0;
    if (!(std::cin >> m >> p >> L >> S)) return 0;

    long long sommetsAvec = (m + 1) * (p + 1);
    long long sommetsSans = m * (p + 1);
    long long economiesOctets = 44LL * (sommetsAvec - sommetsSans);

    std::vector<long long> avec(static_cast<size_t>(S));
    std::vector<long long> sans(static_cast<size_t>(S));

    for (long long k = 0; k < S; ++k) {
        avec[static_cast<size_t>(k)] = (L * ((m - 1) * S + k)) / (m * S);
        sans[static_cast<size_t>(k)] = (L * (m - 1) * (S - k)) / (m * S);
    }

    long long parcourusAvec = avec.back() - avec.front();
    long long parcourusSans = sans.front() - sans.back();

    std::string sens = (sans.back() < sans.front()) ? "SENS SANS INVERSE" : "SENS SANS DROIT";

    std::cout << "SOMMETS AVEC " << sommetsAvec << " SANS " << sommetsSans << "\n";
    std::cout << "ECONOMIE OCTETS " << economiesOctets << "\n";

    std::cout << "AVEC";
    for (long long v : avec) std::cout << " " << v;
    std::cout << "\n";

    std::cout << "SANS";
    for (long long v : sans) std::cout << " " << v;
    std::cout << "\n";

    std::cout << "PARCOURUS AVEC " << parcourusAvec << " SANS " << parcourusSans << "\n";
    std::cout << sens << "\n";

    return 0;
}