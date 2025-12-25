#include <iostream>
#include <vector>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <fstream>

using namespace std;

int getMax(const vector<int>& arr, int& Comparison) {
    int max_val = arr[0];
    for (size_t i = 1; i < arr.size(); i++) {
        Comparison++;
        if (arr[i] > max_val) {
            max_val = arr[i];
        }
    }
    return max_val;
}

void countingSort(vector<int>& arr, int exp, int& Swapcount, int& Comparison, int& basicOpsCount) {
    int n = arr.size();
    vector<int> count(10, 0);

    // Store the count of occurrences
    for (int i = 0; i < n; i++) {
        count[(arr[i] / exp) % 10]++;
        basicOpsCount++;
    }

    // Change count[i] so that count[i] now contains the actual position of this digit in the output array
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
        basicOpsCount++;
    }

    // Traverse the array from the end and sort based on the current digit
    for (int i = n - 1; i >= 0; i--) {
        int pos = count[(arr[i] / exp) % 10] - 1;
        if (pos != i) {
            swap(arr[i], arr[pos]);
            Swapcount++;
            basicOpsCount += 3; // Counting swap operations
        }
        count[(arr[i] / exp) % 10]--;
        basicOpsCount++;
    }
}

void radixSort(vector<int>& arr, int& Swapcount, int& Comparison, int& basicOpsCount) {
    int maxVal = getMax(arr, Comparison);

    // Perform counting sort for every digit.
    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countingSort(arr, exp, Swapcount, Comparison, basicOpsCount);
    }
}

SIZE_T getMemoryUsage() {
    PROCESS_MEMORY_COUNTERS memCounter;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &memCounter, sizeof(memCounter))) {
        return memCounter.WorkingSetSize / 1024;
    }
    return 0;
}

int main() {
    int n;
    int Swapcount = 0;
    int Comparison = 0;
    int basicOpsCount = 0;
    string filename;

    cout << "Enter the filename containing the array elements: ";
    cin >> filename;

    ifstream inputFile(filename);
    if (!inputFile) {
        cout << "Error: Could not open the file!" << endl;
        return 1;
    }

    inputFile >> n;

    if (n <= 0) {
        cout << "Array size must be greater than 0!" << endl;
        return 1;
    }

    vector<int> arr(n);

    for (int i = 0; i < n; i++) {
        inputFile >> arr[i];
    }

    inputFile.close();

    SIZE_T memoryBefore = getMemoryUsage();

    auto start = chrono::high_resolution_clock::now();

    radixSort(arr, Swapcount, Comparison, basicOpsCount);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    SIZE_T memoryAfter = getMemoryUsage();
    SIZE_T memoryUsed = memoryAfter - memoryBefore;

    cout << "Number of swaps: " << Swapcount << endl;
    cout << "Number of comparisons: " << Comparison << endl;
    cout << "Number of basic operations: " << basicOpsCount << endl;
    cout << "Running time: " << duration.count() << " ms" << endl;
    cout << "Memory utilization before sorting: " << memoryBefore << " KB" << endl;
    cout << "Memory utilization after sorting: " << memoryAfter << " KB" << endl;
    cout << "Additional memory used by radix sort: " << memoryUsed << " KB" << endl;

    return 0;
}