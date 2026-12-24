#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long dx, dy, dz;
    std::string mode;
    int N;
    if (!(std::cin >> dx >> dy >> dz >> mode >> N)) return 0;

    long long totalGardees = 0;
    long long sansOmbre = 0;

    for (int i = 0; i < N; ++i) {
        std::string nom;
        int T = 0;
        std::cin >> nom >> T;

        long long avant = 0, arriere = 0, profil = 0, gardees = 0;

        for (int t = 0; t < T; ++t) {
            long long ax, ay, az, bx, by, bz, cx, cy, cz;
            std::cin >> ax >> ay >> az >> bx >> by >> bz >> cx >> cy >> cz;

            long long u1 = bx - ax, u2 = by - ay, u3 = bz - az;
            long long v1 = cx - ax, v2 = cy - ay, v3 = cz - az;

            long long nx = u2 * v3 - u3 * v2;
            long long ny = u3 * v1 - u1 * v3;
            long long nz = u1 * v2 - u2 * v1;

            long long s = -(nx * dx + ny * dy + nz * dz);

            if (s > 0) {
                avant++;
                if (mode != "AVANT") gardees++;
            } else if (s < 0) {
                arriere++;
                if (mode != "ARRIERE") gardees++;
            } else {
                profil++;
            }
        }

        const char* ombre = (gardees == 0) ? "NON" : "OUI";
        if (gardees == 0) sansOmbre++;
        totalGardees += gardees;

        std::cout << nom << " AVANT " << avant
                  << " ARRIERE " << arriere
                  << " PROFIL " << profil
                  << " GARDEES " << gardees
                  << " OMBRE " << ombre << "\n";
    }

    std::cout << "TOTAL GARDEES " << totalGardees << " SANS OMBRE " << sansOmbre << "\n";
    return 0;
}