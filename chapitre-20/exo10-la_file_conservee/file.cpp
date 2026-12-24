#include <iostream>
#include <vector>

struct ResultatTri {
    long long deplacements = 0;
    long long comparaisons = 0;
    std::vector<long long> ordre;
};

static ResultatTri insertionSort(std::vector<long long> arr) {
    ResultatTri res;
    int n = static_cast<int>(arr.size());

    for (int i = 1; i < n; ++i) {
        long long cle = arr[i];
        int j = i - 1;
        while (j >= 0) {
            res.comparaisons++;
            if (arr[j] > cle) {
                arr[j + 1] = arr[j];
                res.deplacements++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = cle;
    }

    res.ordre = arr;
    return res;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<long long> img1(N), img2(N);
    for (int i = 0; i < N; ++i) std::cin >> img1[i];
    for (int i = 0; i < N; ++i) std::cin >> img2[i];

    ResultatTri r1Reconstruite = insertionSort(img1);
    ResultatTri r2Reconstruite = insertionSort(img2);

    // File conservée : part de l'ordre trié de l'image 1, avec les clés de l'image 2
    std::vector<long long> conserveeInput = r1Reconstruite.ordre;
    for (int i = 0; i < N; ++i) {
        conserveeInput[i] = img2[i];
    }
    ResultatTri r2Conservee = insertionSort(conserveeInput);

    long long pire = static_cast<long long>(N) * static_cast<long long>(N - 1) / 2LL;

    std::cout << "IMAGE 1 RECONSTRUITE DEPLACEMENTS " << r1Reconstruite.deplacements
              << " COMPARAISONS " << r1Reconstruite.comparaisons << "\n";
    std::cout << "IMAGE 2 RECONSTRUITE DEPLACEMENTS " << r2Reconstruite.deplacements
              << " COMPARAISONS " << r2Reconstruite.comparaisons << "\n";
    std::cout << "IMAGE 2 CONSERVEE DEPLACEMENTS " << r2Conservee.deplacements
              << " COMPARAISONS " << r2Conservee.comparaisons << "\n";
    std::cout << "PIRE " << pire << "\n";
    return 0;
}