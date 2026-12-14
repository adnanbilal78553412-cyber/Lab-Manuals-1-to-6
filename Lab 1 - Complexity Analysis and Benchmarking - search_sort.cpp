#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

long long linearSearch(const vector<int>& values, int key) {
    for (size_t i = 0; i < values.size(); ++i) {
        if (values[i] == key) return static_cast<long long>(i);
    }
    return -1;
}

long long binarySearch(const vector<int>& values, int key) {
    int low = 0;
    int high = static_cast<int>(values.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (values[mid] == key) return mid;
        if (values[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void insertionSort(vector<int>& values, long long& comparisons) {
    comparisons = 0;
    for (size_t i = 1; i < values.size(); ++i) {
        int current = values[i];
        int j = static_cast<int>(i) - 1;

        while (j >= 0) {
            ++comparisons;
            if (values[j] > current) {
                values[j + 1] = values[j];
                --j;
            } else {
                break;
            }
        }
        values[j + 1] = current;
    }
}

void selectionSort(vector<int>& values) {
    for (size_t i = 0; i < values.size(); ++i) {
        size_t smallest = i;
        for (size_t j = i + 1; j < values.size(); ++j) {
            if (values[j] < values[smallest]) smallest = j;
        }
        swap(values[i], values[smallest]);
    }
}

template <typename Function>
double measureMilliseconds(Function function) {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();
    function();
    chrono::steady_clock::time_point finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count();
}

int main() {
    mt19937 generator(401);
    uniform_int_distribution<int> distribution(1, 100000);
    vector<int> searchData(1000);

    for (size_t i = 0; i < searchData.size(); ++i) searchData[i] = static_cast<int>(i * 2);
    vector<int> sortedSearchData = searchData;

    const int queryCount = 1000000;
    long long linearFound = 0;
    long long binaryFound = 0;

    double linearTime = measureMilliseconds([&]() {
        for (int i = 0; i < queryCount; ++i) {
            int key = distribution(generator) % 2000;
            if (linearSearch(searchData, key) != -1) ++linearFound;
        }
    });

    generator.seed(401);
    double binaryTime = measureMilliseconds([&]() {
        for (int i = 0; i < queryCount; ++i) {
            int key = distribution(generator) % 2000;
            if (binarySearch(sortedSearchData, key) != -1) ++binaryFound;
        }
    });

    cout << fixed << setprecision(3);
    cout << "SEARCH BENCHMARK (" << queryCount << " queries)\n";
    cout << "Linear search: " << linearTime << " ms, found " << linearFound << '\n';
    cout << "Binary search: " << binaryTime << " ms, found " << binaryFound << "\n\n";

    ofstream csv("times.csv");
    csv << "n,insertion_ms,selection_ms,std_sort_ms\n";

    const int sizes[] = {500, 1000, 2000, 3000, 5000};
    cout << "SORTING BENCHMARK\n";
    cout << left << setw(10) << "Size" << setw(18) << "Insertion(ms)"
         << setw(18) << "Selection(ms)" << "std::sort(ms)\n";

    for (size_t s = 0; s < 5; ++s) {
        vector<int> original(sizes[s]);
        for (size_t i = 0; i < original.size(); ++i) original[i] = distribution(generator);

        vector<int> insertionData = original;
        vector<int> selectionData = original;
        vector<int> libraryData = original;
        long long comparisons = 0;

        double insertionTime = measureMilliseconds([&]() {
            insertionSort(insertionData, comparisons);
        });
        double selectionTime = measureMilliseconds([&]() {
            selectionSort(selectionData);
        });
        double libraryTime = measureMilliseconds([&]() {
            sort(libraryData.begin(), libraryData.end());
        });

        csv << sizes[s] << ',' << insertionTime << ',' << selectionTime << ',' << libraryTime << '\n';
        cout << left << setw(10) << sizes[s] << setw(18) << insertionTime
             << setw(18) << selectionTime << libraryTime << '\n';
    }
    csv.close();

    vector<int> sortedValues;
    for (int i = 1; i <= 10; ++i) sortedValues.push_back(i);
    vector<int> reverseValues(sortedValues.rbegin(), sortedValues.rend());
    vector<int> randomValues;
    for (int i = 0; i < 10; ++i) randomValues.push_back(distribution(generator) % 100);

    long long sortedComparisons, reverseComparisons, randomComparisons;
    insertionSort(sortedValues, sortedComparisons);
    insertionSort(reverseValues, reverseComparisons);
    insertionSort(randomValues, randomComparisons);

    cout << "\nINSERTION SORT COMPARISONS\n";
    cout << "Sorted data: " << sortedComparisons << '\n';
    cout << "Reverse data: " << reverseComparisons << '\n';
    cout << "Random data: " << randomComparisons << '\n';
    cout << "\nResults saved in times.csv\n";
    cout << "Complexity: linear search O(n), binary search O(log n), insertion/selection sort O(n^2), std::sort O(n log n).\n";

    return 0;
}
