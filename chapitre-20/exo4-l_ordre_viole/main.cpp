#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>

struct Mat3 {
    double m[3][3] = {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0},
        {0.0, 0.0, 0.0}
    };
};

static Mat3 mul(const Mat3& A, const Mat3& B) {
    Mat3 R;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            double s = 0.0;
            for (int k = 0; k < 3; ++k) {
                s += A.m[i][k] * B.m[k][j];
            }
            R.m[i][j] = s;
        }
    }
    return R;
}

static void printVal(double v) {
    if (std::abs(v) < 0.0005) v = 0.0;
    std::cout << std::fixed << std::setprecision(3) << v;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string mode;
    int N = 0;
    if (!(std::cin >> mode >> N)) return 0;

    struct Entree {
        int rang;
        int parent;
        double x, z, angleDeg;
    };

    struct Noeud {
        int parent;
        Mat3 local;
        Mat3 world;
    };

    std::vector<Noeud> acceptes;
    int refuses = 0;

    const double PI = 3.14159265358979323846;

    for (int k = 1; k <= N; ++k) {
        int p = 0;
        double x = 0.0, z = 0.0, deg = 0.0;
        std::cin >> p >> x >> z >> deg;

        if (mode == "VERIFIE" && p >= static_cast<int>(acceptes.size())) {
            std::cout << "REFUSE " << k << " PARENT " << p << "\n";
            refuses++;
            continue;
        }

        double rad = deg * PI / 180.0;
        double c = std::cos(rad);
        double s = std::sin(rad);

        Mat3 loc;
        loc.m[0][0] = c;  loc.m[0][1] = s;  loc.m[0][2] = x;
        loc.m[1][0] = -s; loc.m[1][1] = c;  loc.m[1][2] = z;
        loc.m[2][0] = 0.0; loc.m[2][1] = 0.0; loc.m[2][2] = 1.0;

        Noeud nd;
        nd.parent = p;
        nd.local = loc;
        acceptes.push_back(nd);
    }

    for (size_t i = 0; i < acceptes.size(); ++i) {
        int p = acceptes[i].parent;
        if (p < 0) {
            acceptes[i].world = acceptes[i].local;
        } else if (p < static_cast<int>(acceptes.size())) {
            acceptes[i].world = mul(acceptes[p].world, acceptes[i].local);
        }
    }

    for (size_t i = 0; i < acceptes.size(); ++i) {
        const Mat3& w = acceptes[i].world;
        if (w.m[2][2] == 0.0) {
            std::cout << i << " NUL\n";
        } else {
            std::cout << i << " ";
            printVal(w.m[0][2]);
            std::cout << " ";
            printVal(w.m[1][2]);
            std::cout << "\n";
        }
    }

    std::cout << "ACCEPTES " << acceptes.size() << " REFUSES " << refuses << "\n";
    return 0;
}