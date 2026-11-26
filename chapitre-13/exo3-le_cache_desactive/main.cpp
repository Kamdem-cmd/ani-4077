#include <iostream>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    long long N = 0;
    if (!(std::cin >> N)) return 0;

    long long ancien = 4LL * N;
    long long demandees = 1LL + 3LL * N;

    int cacheCible = 0;
    int cacheProg = 0;
    int cacheTex = 0;
    int cacheTab = 0;

    long long emisCible = 0;
    long long emisProg = 0;
    long long emisTex = 0;
    long long emisTab = 0;

    // La passe demande la cible 0 (déjà 0 au départ)
    if (0 != cacheCible) {
        cacheCible = 0;
        emisCible++;
    }

    for (long long i = 0; i < N; ++i) {
        int P = 0, T = 0, M = 0;
        std::cin >> P >> T >> M;

        if (P != cacheProg) {
            cacheProg = P;
            emisProg++;
        }
        if (T != cacheTex) {
            cacheTex = T;
            emisTex++;
        }
        if (M != cacheTab) {
            cacheTab = M;
            emisTab++;
        }
    }

    long long avecCache = emisProg + emisTex + emisTab + emisCible;
    long long eviteesAvec = demandees - avecCache;

    long long sansCache = (3LL * N) + emisCible;
    long long eviteesSans = demandees - sansCache;

    long long deliage = ancien - demandees;
    long long gainCache = eviteesAvec;
    long long ecartTotal = ancien - avecCache;

    std::cout << "ANCIEN " << ancien << "\n";
    std::cout << "DEMANDEES " << demandees << "\n";
    std::cout << "AVEC CACHE " << avecCache << " EVITEES " << eviteesAvec << "\n";
    std::cout << "SANS CACHE " << sansCache << " EVITEES " << eviteesSans << "\n";
    std::cout << "EMIS PROGRAMME " << emisProg
              << " TEXTURE " << emisTex
              << " TABLEAU " << emisTab
              << " CIBLE " << emisCible << "\n";
    std::cout << "ECART TOTAL " << ecartTotal
              << " DELIAGE " << deliage
              << " CACHE " << gainCache << "\n";

    return 0;
}