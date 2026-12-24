#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

struct Fragment {
    double nx, ny, nz;
    double lx, ly, lz;
    double z, d;
    std::string etat;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int B = 0;
    if (!(std::cin >> B)) return 0;

    if (B == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<std::string> biaisStr(B);
    std::vector<double> biaisVal(B);
    for (int i = 0; i < B; ++i) {
        std::cin >> biaisStr[i];
        biaisVal[i] = std::stod(biaisStr[i]);
    }

    int F = 0;
    std::cin >> F;

    std::vector<Fragment> frags(F);
    for (int i = 0; i < F; ++i) {
        std::cin >> frags[i].nx >> frags[i].ny >> frags[i].nz
                 >> frags[i].lx >> frags[i].ly >> frags[i].lz
                 >> frags[i].z >> frags[i].d >> frags[i].etat;
    }

    for (int i = 0; i < B; ++i) {
        double b = biaisVal[i];
        long long acne = 0;
        long long peter = 0;
        long long justes = 0;
        std::string verdicts;

        if (F == 0) {
            verdicts = "AUCUN";
        } else {
            verdicts.reserve(F);
            for (int j = 0; j < F; ++j) {
                const Fragment& f = frags[j];
                double lenN = std::sqrt(f.nx * f.nx + f.ny * f.ny + f.nz * f.nz);
                double lenL = std::sqrt(f.lx * f.lx + f.ly * f.ly + f.lz * f.lz);

                double nx = f.nx / lenN;
                double ny = f.ny / lenN;
                double nz = f.nz / lenN;
                double lx = f.lx / lenL;
                double ly = f.ly / lenL;
                double lz = f.lz / lenL;

                double c = -(nx * lx + ny * ly + nz * lz);
                if (c < 0.0) c = 0.0;

                double pente = 1.0 - c;
                double biaisEff = b * (0.35 + 1.65 * pente);

                bool declareOmbre = (f.z - biaisEff) > f.d;
                if (f.etat == "SOLEIL" && declareOmbre) {
                    acne++;
                    verdicts.push_back('A');
                } else if (f.etat == "OMBRE" && !declareOmbre) {
                    peter++;
                    verdicts.push_back('P');
                } else {
                    justes++;
                    verdicts.push_back('J');
                }
            }
        }

        std::cout << "BIAIS " << biaisStr[i]
                  << " ACNE " << acne
                  << " PETER " << peter
                  << " JUSTES " << justes
                  << " VERDICTS " << verdicts << "\n";
    }

    return 0;
}