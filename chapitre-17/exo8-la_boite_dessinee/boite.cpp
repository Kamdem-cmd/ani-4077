#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

struct Vec3 {
    double x = 0.0, y = 0.0, z = 0.0;
};

std::string fmt3(double v) {
    double r = std::llround(v * 1000.0) / 1000.0;
    if (std::abs(r) < 0.0005) r = 0.0;
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(3) << r;
    return oss.str();
}

Vec3 rotateY(const Vec3& p, double rad) {
    double c = std::cos(rad);
    double s = std::sin(rad);
    return {
        p.x * c + p.z * s,
        p.y,
        -p.x * s + p.z * c
    };
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N) || N <= 0) return 0;

    std::vector<Vec3> pts(N);
    Vec3 mn{0.0, 0.0, 0.0}, mx{0.0, 0.0, 0.0};

    for (int i = 0; i < N; ++i) {
        std::cin >> pts[i].x >> pts[i].y >> pts[i].z;
        if (i == 0) {
            mn = mx = pts[i];
        } else {
            mn.x = std::min(mn.x, pts[i].x);
            mn.y = std::min(mn.y, pts[i].y);
            mn.z = std::min(mn.z, pts[i].z);
            mx.x = std::max(mx.x, pts[i].x);
            mx.y = std::max(mx.y, pts[i].y);
            mx.z = std::max(mx.z, pts[i].z);
        }
    }

    double S = 0.0;
    int K = 0;
    std::cin >> S >> K;

    std::vector<int> angles(K);
    for (int i = 0; i < K; ++i) {
        std::cin >> angles[i];
    }

    Vec3 centre{
        0.5 * (mn.x + mx.x),
        0.5 * (mn.y + mx.y),
        0.5 * (mn.z + mx.z)
    };

    double lx0 = mx.x - mn.x;
    double ly0 = mx.y - mn.y;
    double lz0 = mx.z - mn.z;
    double maxCote = std::max({lx0, ly0, lz0});
    double denom = (maxCote == 0.0) ? 1.0 : maxCote;
    double echelle = S / denom;

    std::cout << "MIN " << fmt3(mn.x) << " " << fmt3(mn.y) << " " << fmt3(mn.z) << "\n";
    std::cout << "MAX " << fmt3(mx.x) << " " << fmt3(mx.y) << " " << fmt3(mx.z) << "\n";
    std::cout << "CENTRE " << fmt3(centre.x) << " " << fmt3(centre.y) << " " << fmt3(centre.z) << "\n";
    std::cout << "PLUS GRAND COTE " << fmt3(maxCote) << "\n";
    std::cout << "ECHELLE " << fmt3(echelle) << "\n";

    Vec3 coins[8] = {
        {mn.x, mn.y, mn.z}, {mx.x, mn.y, mn.z},
        {mn.x, mx.y, mn.z}, {mx.x, mx.y, mn.z},
        {mn.x, mn.y, mx.z}, {mx.x, mn.y, mx.z},
        {mn.x, mx.y, mx.z}, {mx.x, mx.y, mx.z}
    };

    const double PI = 3.14159265358979323846;

    for (int deg : angles) {
        double rad = static_cast<double>(deg) * PI / 180.0;

        double sMinX = 0.0, sMaxX = 0.0, sMinZ = 0.0, sMaxZ = 0.0;
        for (int i = 0; i < N; ++i) {
            Vec3 r = rotateY(pts[i], rad);
            if (i == 0) {
                sMinX = sMaxX = r.x;
                sMinZ = sMaxZ = r.z;
            } else {
                sMinX = std::min(sMinX, r.x);
                sMaxX = std::max(sMaxX, r.x);
                sMinZ = std::min(sMinZ, r.z);
                sMaxZ = std::max(sMaxZ, r.z);
            }
        }
        double serreeLx = sMaxX - sMinX;
        double serreeLz = sMaxZ - sMinZ;

        double bMinX = 0.0, bMaxX = 0.0, bMinZ = 0.0, bMaxZ = 0.0;
        for (int c = 0; c < 8; ++c) {
            Vec3 r = rotateY(coins[c], rad);
            if (c == 0) {
                bMinX = bMaxX = r.x;
                bMinZ = bMaxZ = r.z;
            } else {
                bMinX = std::min(bMinX, r.x);
                bMaxX = std::max(bMaxX, r.x);
                bMinZ = std::min(bMinZ, r.z);
                bMaxZ = std::max(bMaxZ, r.z);
            }
        }
        double boiteLx = bMaxX - bMinX;
        double boiteLz = bMaxZ - bMinZ;

        double surfSerree = serreeLx * serreeLz;
        double surfBoite = boiteLx * boiteLz;
        long long p = 100;
        if (surfSerree > 0.0) {
            double pct = (surfBoite / surfSerree) * 100.0;
            p = static_cast<long long>(std::floor(pct + 0.5));
        }

        std::cout << "ANGLE " << deg
                  << " SERREE " << fmt3(serreeLx) << " " << fmt3(serreeLz)
                  << " BOITE " << fmt3(boiteLx) << " " << fmt3(boiteLz)
                  << " SURFACE " << p << "\n";
    }

    return 0;
}