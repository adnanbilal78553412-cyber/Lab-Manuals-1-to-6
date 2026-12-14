#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;

void mergeParts(vector<int>& values, vector<int>& temporary, int left, int middle, int right) {
    int i = left;
    int j = middle + 1;
    int k = left;

    while (i <= middle && j <= right) {
        if (values[i] <= values[j]) temporary[k++] = values[i++];
        else temporary[k++] = values[j++];
    }

    while (i <= middle) temporary[k++] = values[i++];
    while (j <= right) temporary[k++] = values[j++];

    for (int index = left; index <= right; ++index) values[index] = temporary[index];
}

void mergeSort(vector<int>& values, vector<int>& temporary, int left, int right) {
    if (left >= right) return;
    int middle = left + (right - left) / 2;
    mergeSort(values, temporary, left, middle);
    mergeSort(values, temporary, middle + 1, right);
    mergeParts(values, temporary, left, middle, right);
}

int medianOfThree(const vector<int>& values, int left, int right) {
    int middle = left + (right - left) / 2;
    int a = values[left];
    int b = values[middle];
    int c = values[right];

    if ((a <= b && b <= c) || (c <= b && b <= a)) return middle;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return left;
    return right;
}

int partition(vector<int>& values, int left, int right, int pivotChoice, mt19937& generator) {
    int pivotIndex = left;

    if (pivotChoice == 1) {
        uniform_int_distribution<int> distribution(left, right);
        pivotIndex = distribution(generator);
    } else if (pivotChoice == 2) {
        pivotIndex = medianOfThree(values, left, right);
    }

    swap(values[pivotIndex], values[right]);
    int pivot = values[right];
    int smaller = left - 1;

    for (int current = left; current < right; ++current) {
        if (values[current] <= pivot) {
            ++smaller;
            swap(values[smaller], values[current]);
        }
    }

    swap(values[smaller + 1], values[right]);
    return smaller + 1;
}

void quickSort(vector<int>& values, int left, int right, int pivotChoice, mt19937& generator) {
    if (left >= right) return;
    int pivotPosition = partition(values, left, right, pivotChoice, generator);
    quickSort(values, left, pivotPosition - 1, pivotChoice, generator);
    quickSort(values, pivotPosition + 1, right, pivotChoice, generator);
}

double timeSort(vector<int> values, int algorithm, int pivotChoice) {
    chrono::steady_clock::time_point start = chrono::steady_clock::now();

    if (algorithm == 0) {
        vector<int> temporary(values.size());
        if (!values.empty()) mergeSort(values, temporary, 0, static_cast<int>(values.size()) - 1);
    } else {
        mt19937 generator(405);
        if (!values.empty()) quickSort(values, 0, static_cast<int>(values.size()) - 1, pivotChoice, generator);
    }

    chrono::steady_clock::time_point finish = chrono::steady_clock::now();
    return chrono::duration<double, milli>(finish - start).count();
}

int main() {
    mt19937 generator(405);
    uniform_int_distribution<int> distribution(1, 100000);

    vector<int> sample;
    for (int i = 0; i < 20; ++i) sample.push_back(distribution(generator));
    vector<int> mergeSample = sample;
    vector<int> temporary(mergeSample.size());
    mergeSort(mergeSample, temporary, 0, static_cast<int>(mergeSample.size()) - 1);

    cout << "MERGE SORT RESULT\n";
    for (size_t i = 0; i < mergeSample.size(); ++i) cout << mergeSample[i] << ' ';
    cout << "\nVerified: " << (is_sorted(mergeSample.begin(), mergeSample.end()) ? "Yes" : "No") << "\n\n";

    cout << "QUICK SORT PIVOT STRATEGIES\n";
    cout << "1. First element  2. Random pivot  3. Median-of-three\n";
    for (int choice = 0; choice < 3; ++choice) {
        vector<int> values = sample;
        mt19937 localGenerator(405);
        quickSort(values, 0, static_cast<int>(values.size()) - 1, choice, localGenerator);
        cout << (choice == 0 ? "First" : choice == 1 ? "Random" : "Median-of-three")
             << " pivot verified: " << (is_sorted(values.begin(), values.end()) ? "Yes" : "No") << '\n';
    }

    cout << "\nBENCHMARK ON DIFFERENT INPUT PATTERNS\n";
    cout << left << setw(18) << "Input" << setw(18) << "Merge(ms)"
         << setw(18) << "First pivot(ms)" << setw(18) << "Random(ms)"
         << "Median-three(ms)\n";

    const int count = 3000;
    vector<int> randomData(count);
    for (int i = 0; i < count; ++i) randomData[i] = distribution(generator);

    vector<int> sortedData = randomData;
    sort(sortedData.begin(), sortedData.end());

    vector<int> nearlySorted = sortedData;
    for (int i = 0; i < 60; ++i) {
        int first = generator() % count;
        int second = generator() % count;
        swap(nearlySorted[first], nearlySorted[second]);
    }

    vector<pair<string, vector<int> > > testSets;
    testSets.push_back(make_pair("Random", randomData));
    testSets.push_back(make_pair("Sorted", sortedData));
    testSets.push_back(make_pair("Nearly sorted", nearlySorted));

    cout << fixed << setprecision(3);
    for (size_t i = 0; i < testSets.size(); ++i) {
        const vector<int>& values = testSets[i].second;
        cout << left << setw(18) << testSets[i].first
             << setw(18) << timeSort(values, 0, 0)
             << setw(18) << timeSort(values, 1, 0)
             << setw(18) << timeSort(values, 1, 1)
             << timeSort(values, 1, 2) << '\n';
    }

    cout << "\nRECURRENCE RESULTS\n";
    cout << "T(n) = 2T(n/2) + n       -> O(n log n)\n";
    cout << "T(n) = T(n/2) + 1        -> O(log n)\n";
    cout << "T(n) = 2T(n/2) + 1       -> O(n)\n";

    cout << "\nMerge sort is stable because equal elements are taken from the left half first.\n";
    cout << "Quick sort worst case is O(n^2); random or median-of-three pivots reduce the chance of poor partitions.\n";
    cout << "Tail-recursion elimination replaces one recursive call with iteration to reduce stack use.\n";

    return 0;
}
