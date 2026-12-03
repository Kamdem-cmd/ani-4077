#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <deque>

struct Fichier {
    std::string nom;
    int g = 0;
    int porte = 0;
    std::vector<std::string> includes;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int F = 0;
    if (!(std::cin >> F)) return 0;

    std::vector<Fichier> fichiers(F);
    std::map<std::string, int> nameToIdx;

    for (int i = 0; i < F; ++i) {
        int k = 0;
        std::cin >> fichiers[i].nom >> fichiers[i].g >> fichiers[i].porte >> k;
        fichiers[i].includes.resize(k);
        for (int j = 0; j < k; ++j) {
            std::cin >> fichiers[i].includes[j];
        }
        nameToIdx[fichiers[i].nom] = i;
    }

    // Construire la liste d'adjacence (indices dans fichiers)
    std::vector<std::vector<int>> adj(F);
    for (int i = 0; i < F; ++i) {
        for (const auto& inc : fichiers[i].includes) {
            auto it = nameToIdx.find(inc);
            if (it != nameToIdx.end()) {
                adj[i].push_back(it->second);
            }
        }
        // Si X.h, lien vers X.cpp s'il existe dans l'entrée
        if (fichiers[i].nom.size() >= 2 &&
            fichiers[i].nom.substr(fichiers[i].nom.size() - 2) == ".h") {
            std::string cppName = fichiers[i].nom.substr(0, fichiers[i].nom.size() - 2) + ".cpp";
            auto it = nameToIdx.find(cppName);
            if (it != nameToIdx.end()) {
                adj[i].push_back(it->second);
            }
        }
    }

    int totalFuites = 0;
    int totalLibres = 0;

    for (int i = 0; i < F; ++i) {
        if (fichiers[i].porte == 1) {
            std::cout << fichiers[i].nom << " PORTE\n";
            continue;
        }
        if (fichiers[i].g > 0) {
            std::cout << fichiers[i].nom << " PARLE " << fichiers[i].g << "\n";
            continue;
        }

        // BFS pour trouver le fichier avec g > 0 le plus proche (sans entrer dans les portes)
        std::vector<int> dist(F, -1);
        std::deque<int> q;
        dist[i] = 0;
        q.push_back(i);

        int bestDist = -1;
        int bestTarget = -1;

        while (!q.empty()) {
            int u = q.front();
            q.pop_front();

            if (bestDist != -1 && dist[u] >= bestDist) {
                continue;
            }

            for (int v : adj[u]) {
                if (dist[v] != -1) continue;
                if (fichiers[v].porte == 1) continue; // On n'entre jamais dans une porte

                dist[v] = dist[u] + 1;
                if (fichiers[v].g > 0) {
                    if (bestDist == -1 || dist[v] < bestDist || (dist[v] == bestDist && v < bestTarget)) {
                        bestDist = dist[v];
                        bestTarget = v;
                    }
                }
                q.push_back(v);
            }
        }

        if (bestTarget != -1) {
            std::cout << fichiers[i].nom << " FUITE " << bestDist << " " << fichiers[bestTarget].nom << "\n";
            totalFuites++;
        } else {
            std::cout << fichiers[i].nom << " LIBRE\n";
            totalLibres++;
        }
    }

    std::cout << "FUITES " << totalFuites << "\n";
    std::cout << "LIBRES " << totalLibres << "\n";

    return 0;
}