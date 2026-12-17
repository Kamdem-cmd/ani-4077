#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <sstream>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
};

double dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

Vec3 normalize(const Vec3& v) {
    double len = std::sqrt(dot(v, v));
    if (len == 0.0) return {0.0, 0.0, 0.0};
    return {v.x / len, v.y / len, v.z / len};
}

std::string fmtFixed(double val, int decimals) {
    double scale = std::pow(10.0, decimals);
    double rounded = std::llround(val * scale) / scale;
    if (std::abs(rounded) < 0.5 / scale) {
        rounded = 0.0;
    }
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(decimals) << rounded;
    return oss.str();
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    Vec3 N_in, T_in, L_in;
    int rByte = 0, gByte = 0, bByte = 0;
    double seuilDeg = 0.0;

    if (!(std::cin >> N_in.x >> N_in.y >> N_in.z)) return 0;
    std::cin >> T_in.x >> T_in.y >> T_in.z;
    std::cin >> rByte >> gByte >> bByte;
    std::cin >> L_in.x >> L_in.y >> L_in.z;
    std::cin >> seuilDeg;

    int K = 0;
    std::cin >> K;
    std::vector<double> forces(K);
    for (int i = 0; i < K; ++i) {
        std::cin >> forces[i];
    }

    Vec3 N = normalize(N_in);
    double proj = dot(N, T_in);
    Vec3 T = normalize({T_in.x - N.x * proj, T_in.y - N.y * proj, T_in.z - N.z * proj});
    Vec3 B = cross(N, T);
    Vec3 L = normalize(L_in);

    double mx = 2.0 * (static_cast<double>(rByte) / 255.0) - 1.0;
    double my = 2.0 * (static_cast<double>(gByte) / 255.0) - 1.0;
    double mz = 2.0 * (static_cast<double>(bByte) / 255.0) - 1.0;

    const double PI = 3.14159265358979323846;

    for (int i = 0; i < K; ++i) {
        double f = forces[i];
        Vec3 n = normalize({
            T.x * (f * mx) + B.x * (f * my) + N.x * mz,
            T.y * (f * mx) + B.y * (f * my) + N.y * mz,
            T.z * (f * mx) + B.z * (f * my) + N.z * mz
        });

        double cosAngle = std::clamp(dot(n, N), -1.0, 1.0);
        double angleDeg = std::acos(cosAngle) * 180.0 / PI;
        double diffus = std::max(0.0, dot(n, L));

        std::string etat = (angleDeg > seuilDeg) ? "EXCESSIF" : "CREDIBLE";

        std::cout << "FORCE " << fmtFixed(f, 2)
                  << " ANGLE " << fmtFixed(angleDeg, 2)
                  << " DIFFUS " << fmtFixed(diffus, 3)
                  << " " << etat << "\n";
    }

    double seuilRad = seuilDeg * PI / 180.0;
    double denom = std::sqrt(mx * mx + my * my);
    double limite = (denom > 0.0) ? (std::tan(seuilRad) * mz / denom) : 0.0;

    std::cout << "LIMITE " << fmtFixed(limite, 3) << "\n";

    return 0;
}