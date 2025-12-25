#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <algorithm>

using namespace std;

// Function to perform binary search to find the position for insertion
int binarySearch(const vector<float>& arr, float key, int low, int high, int& comparisonCount) {
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisonCount++;  // Counting comparisons in binary search
        if (arr[mid] == key)
            return mid + 1;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return low;
}

// Optimized insertion sort with binary search
void insertionSort(vector<float>& arr, int& swapCount, int& comparisonCount) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;

        // Find the correct position to insert `key` using binary search
        int loc = binarySearch(arr, key, 0, j, comparisonCount);

        // Shift elements to the right to create space for the key
        while (j >= loc) {
            arr[j + 1] = arr[j];
            swapCount++;  // Counting swaps
            j--;
        }
        arr[j + 1] = key;
    }
}

// Function to get memory usage in KB
SIZE_T getMemoryUsageKB() {
    PROCESS_MEMORY_COUNTERS_EX pmc;
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc));
    return pmc.PrivateUsage / 1024;
}

// Function to perform bucket sort
vector<float> bucketSort(float arr[], int n, int& swapCount, int& comparisonCount) {
    int bucketCount = min(max(n / 10, 10), 100);  // Use 10 to 100 buckets
    vector<vector<float>> buckets(bucketCount);

    // Find the minimum and maximum values in the array
    float minValue = *min_element(arr, arr + n);
    float maxValue = *max_element(arr, arr + n);

    // Distribute elements into buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = static_cast<int>((arr[i] - minValue) / (maxValue - minValue + 1e-9) * bucketCount);
        bucketIndex = min(bucketCount - 1, max(bucketIndex, 0));  // Clamp index within range
        buckets[bucketIndex].push_back(arr[i]);
    }

    // Sort individual buckets using optimized insertion sort
    for (int i = 0; i < bucketCount; i++) {
        if (buckets[i].size() > 1) {  // Sort only if the bucket has more than 1 element
            int localSwapCount = 0;
            int localComparisonCount = 0;
            insertionSort(buckets[i], localSwapCount, localComparisonCount);
            swapCount += localSwapCount;
            comparisonCount += localComparisonCount;
        }
    }

    // Concatenate all sorted buckets into a sorted array
    vector<float> sortedArray;
    sortedArray.reserve(n);  // Reserve space to avoid multiple allocations
    for (const auto& bucket : buckets) {
        if (!bucket.empty()) {
            sortedArray.insert(sortedArray.end(), bucket.begin(), bucket.end());
        }
    }

    return sortedArray;
}

int main() {
    string filename;
    cout << "Enter the filename containing the array elements: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Unable to open file." << endl;
        return 1;
    }

    int n;
    file >> n;
    float* arr = new float[n];

    for (int i = 0; i < n; i++) {
        file >> arr[i];
    }

    file.close();

    int swapCount = 0;
    int comparisonCount = 0;

    SIZE_T memoryBefore = getMemoryUsageKB();
    auto start = chrono::high_resolution_clock::now();
    vector<float> sortedArray = bucketSort(arr, n, swapCount, comparisonCount);
    auto end = chrono::high_resolution_clock::now();
    SIZE_T memoryAfter = getMemoryUsageKB();

    cout << "Number of swaps: " << swapCount << endl;
    cout << "Number of comparisons: " << comparisonCount << endl;
    cout << "Running time: " << chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000.0 << " ms" << endl;

    cout << "Memory usage before sorting: " << memoryBefore << " KB" << endl;
    cout << "Memory usage after sorting: " << memoryAfter << " KB" << endl;
    cout << "Additional memory used by bucket sort: " << memoryAfter - memoryBefore << " KB" << endl;

    delete[] arr;
    return 0;
}
