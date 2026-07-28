#include <LEDA/core/sortseq.h>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>

using namespace leda;

void performanceTestSortSeq() {
    sortseq<int, int> sseq;
    int n = 1000000;  // Διάλεξε ένα μεγάλο μέγεθος
    std::vector<int> randomData(n);

    // Γέμισμα με τυχαία δεδομένα
    srand(time(0));
    for (int i = 0; i < n; i++) {
        randomData[i] = rand() % 100000;
    }

    // Μέτρηση χρόνου για εισαγωγές στο sortseq
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        sseq.insert(randomData[i], randomData[i]);
    }
    clock_t end = clock();
    double insertionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "SortSeq Insertion Time: " << insertionTime << " seconds.\n";

    start = clock();
    for (int i = 0; i < n; i += 2) {
        sseq.lookup(randomData[i]);
    }
    end = clock();
    double searchTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "SortSeq Search Time: " << searchTime << " seconds.\n";

    start = clock();
    for (int i = 0; i < n; i += 2) {
        sseq.del(randomData[i]);
    }
    end = clock();
    double deletionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "SortSeq Deletion Time: " << deletionTime << " seconds.\n";
}
