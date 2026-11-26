#include <iostream>
#include <string>
#include <vector>
#include <cctype>

bool isWordChar(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) || c == '_';
}

bool hasOpenGLName(const std::string& line) {
    if (line.find("//") != std::string::npos) {
        return false;
    }

    for (size_t i = 0; i < line.size(); ++i) {
        bool startOfWord = (i == 0) || !isWordChar(line[i - 1]);
        if (!startOfWord) continue;

        if (i + 2 < line.size() && line[i] == 'g' && line[i + 1] == 'l' &&
            std::isupper(static_cast<unsigned char>(line[i + 2]))) {
            return true;
        }
        if (i + 2 < line.size() && line[i] == 'G' && line[i + 1] == 'L' && line[i + 2] == '_') {
            return true;
        }
    }
    return false;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int V = 0;
    if (!(std::cin >> V)) return 0;

    std::string premierePropre = "AUCUNE";
    int rechutes = 0;
    bool prevPropre = false;
    bool lastPropre = false;

    for (int v = 0; v < V; ++v) {
        std::string kw, nom;
        int K = 0;
        std::cin >> kw >> nom >> K;

        std::string dummy;
        std::getline(std::cin, dummy);

        std::vector<int> signalees;
        for (int lineNum = 1; lineNum <= K; ++lineNum) {
            std::string line;
            std::getline(std::cin, line);
            if (hasOpenGLName(line)) {
                signalees.push_back(lineNum);
            }
        }

        bool isPropre = signalees.empty();
        if (isPropre) {
            std::cout << nom << " PROPRE\n";
            if (premierePropre == "AUCUNE") {
                premierePropre = nom;
            }
        } else {
            std::cout << nom << " SALE";
            for (int l : signalees) {
                std::cout << " " << l;
            }
            std::cout << "\n";
            if (prevPropre) {
                rechutes++;
            }
        }

        prevPropre = isPropre;
        lastPropre = isPropre;
    }

    std::cout << "PREMIERE PROPRE " << premierePropre << "\n";
    std::cout << "RECHUTES " << rechutes << "\n";
    if (V == 0) {
        std::cout << "SCRIPT AUCUN\n";
    } else if (lastPropre) {
        std::cout << "SCRIPT OK\n";
    } else {
        std::cout << "SCRIPT ECHEC\n";
    }

    return 0;
}