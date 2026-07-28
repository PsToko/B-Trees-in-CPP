#include <LEDA/core/dictionary.h>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <ctime>

using namespace leda;

void performanceTestDictionary() {
    dictionary<int, int> dict;
    int n = 1000000;  // Διάλεξε ένα μεγάλο μέγεθος
    std::vector<int> randomData(n);

    // Γέμισμα με τυχαία δεδομένα
    srand(time(0));
    for (int i = 0; i < n; i++) {
        randomData[i] = rand() % 100000;
    }

    // Μέτρηση χρόνου για εισαγωγές στο dictionary
    clock_t start = clock();
    for (int i = 0; i < n; i++) {
        dict.insert(randomData[i], randomData[i]);
    }
    clock_t end = clock();
    double insertionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "Dictionary Insertion Time: " << insertionTime << " seconds.\n";

    // Μέτρηση χρόνου για αναζητήσεις στο dictionary
    start = clock();
    for (int i = 0; i < n; i += 2) {
        dict.lookup(randomData[i]);
    }
    end = clock();
    double searchTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "Dictionary Search Time: " << searchTime << " seconds.\n";

    // Μέτρηση χρόνου για διαγραφές στο dictionary
    start = clock();
    for (int i = 0; i < n; i += 2) {
        dict.del(randomData[i]);
    }
    end = clock();
    double deletionTime = double(end - start) / CLOCKS_PER_SEC;
    std::cout << "Dictionary Deletion Time: " << deletionTime << " seconds.\n";
}

