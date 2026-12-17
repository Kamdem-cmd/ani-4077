#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
};

struct RGB {
    int r = 0, g = 0, b = 0;
    bool operator==(const RGB& o) const {
        return r == o.r && g == o.g && b == o.b;
    }
    bool operator!=(const RGB& o) const {
        return !(*this == o);
    }
};

struct Sommet {
    double x, y, z;
    double nx, ny, nz;
    double u, v;
    double tx, ty, tz;
    int tr, tg, tb;
};

int toByte(double c) {
    return static_cast<int>(std::floor(c * 255.0 + 0.5));
}

double fracPart(double val) {
    return val - std::floor(val);
}

Vec3 normVec(double x, double y, double z) {
    double len = std::sqrt(x * x + y * y + z * z);
    if (len == 0.0) return {0.0, 0.0, 0.0};
    return {x / len, y / len, z / len};
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    if (N == 0) {
        std::cout << "AUCUN\n";
        return 0;
    }

    std::vector<Sommet> sommets(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> sommets[i].x >> sommets[i].y >> sommets[i].z
                 >> sommets[i].nx >> sommets[i].ny >> sommets[i].nz
                 >> sommets[i].u >> sommets[i].v
                 >> sommets[i].tx >> sommets[i].ty >> sommets[i].tz
                 >> sommets[i].tr >> sommets[i].tg >> sommets[i].tb;
    }

    // Lumiere (0.4, 0.8, 0.5) normalisee
    Vec3 L = normVec(0.4, 0.8, 0.5);

    std::vector<RGB> normColors(N);

    for (int k = 0; k < N; ++k) {
        const Sommet& s = sommets[k];
        Vec3 n = normVec(s.nx, s.ny, s.nz);
        Vec3 t = normVec(s.tx, s.ty, s.tz);

        RGB cNorm{
            toByte(n.x * 0.5 + 0.5),
            toByte(n.y * 0.5 + 0.5),
            toByte(n.z * 0.5 + 0.5)
        };
        normColors[k] = cNorm;

        RGB cUv{
            toByte(fracPart(s.u)),
            toByte(fracPart(s.v)),
            toByte(0.25)
        };

        RGB cTang{
            toByte(t.x * 0.5 + 0.5),
            toByte(t.y * 0.5 + 0.5),
            toByte(t.z * 0.5 + 0.5)
        };

        double j = std::max(0.0, n.x * L.x + n.y * L.y + n.z * L.z);
        double factor = 0.35 + 0.65 * j;
        RGB cTex{
            static_cast<int>(std::floor(s.tr * factor + 0.5)),
            static_cast<int>(std::floor(s.tg * factor + 0.5)),
            static_cast<int>(std::floor(s.tb * factor + 0.5))
        };

        std::cout << k
                  << " NORMALES " << cNorm.r << " " << cNorm.g << " " << cNorm.b
                  << " UV " << cUv.r << " " << cUv.g << " " << cUv.b
                  << " TANGENTES " << cTang.r << " " << cTang.g << " " << cTang.b
                  << " TEXTURE " << cTex.r << " " << cTex.g << " " << cTex.b << "\n";
    }

    // Positions distinctes et aretes vives
    struct PosGroup {
        double x, y, z;
        std::vector<int> indices;
    };
    std::vector<PosGroup> groupes;

    for (int i = 0; i < N; ++i) {
        int found = -1;
        for (size_t g = 0; g < groupes.size(); ++g) {
            if (groupes[g].x == sommets[i].x &&
                groupes[g].y == sommets[i].y &&
                groupes[g].z == sommets[i].z) {
                found = static_cast<int>(g);
                break;
            }
        }
        if (found == -1) {
            groupes.push_back({sommets[i].x, sommets[i].y, sommets[i].z, {i}});
        } else {
            groupes[found].indices.push_back(i);
        }
    }

    long long aretesVives = 0;
    for (const auto& grp : groupes) {
        if (grp.indices.size() > 1) {
            const RGB& first = normColors[grp.indices[0]];
            bool diff = false;
            for (size_t idx = 1; idx < grp.indices.size(); ++idx) {
                if (normColors[grp.indices[idx]] != first) {
                    diff = true;
                    break;
                }
            }
            if (diff) aretesVives++;
        }
    }

    std::cout << "POSITIONS " << groupes.size() << " SOMMETS " << N << "\n";
    std::cout << "ARETES VIVES " << aretesVives << "\n";

    return 0;
}