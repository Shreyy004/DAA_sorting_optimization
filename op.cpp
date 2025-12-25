#include <iostream>
#include <vector>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <fstream>

using namespace std;

// Function to perform insertion sort and count swaps and comparisons
void insertionSort(vector<float> &arr, int &swapCount, int &comparisonCount) {
    int n = arr.size();
    
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        
        // Move elements of arr[0..i-1], that are greater than key, to one position ahead
        while (j >= 0 && arr[j] > key) {
            comparisonCount++;
            swapCount++;
            arr[j + 1] = arr[j];
            j--;
        }
        if (j >= 0) {
            comparisonCount++; // For the last comparison that fails
        }
        arr[j + 1] = key;
    }
}

SIZE_T getMemoryUsageKB() {
    PROCESS_MEMORY_COUNTERS_EX pmc;
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc));
    return pmc.PrivateUsage / 1024;
}

int main() {
    int numberOfElements;
    string filename;

    cout << "Enter the filename: ";
    cin >> filename;

    ifstream inputFile(filename);
    if (!inputFile) {
        cout << "Error: Could not open the file!" << endl;
        return 1;
    }

    inputFile >> numberOfElements;
    vector<float> numbers(numberOfElements);

    for (int i = 0; i < numberOfElements; i++) {
        inputFile >> numbers[i];
    }

    inputFile.close();

    int swapCount = 0;
    int comparisonCount = 0;

    SIZE_T memoryBefore = getMemoryUsageKB();
    auto start = chrono::high_resolution_clock::now();

    insertionSort(numbers, swapCount, comparisonCount);

    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> duration = end - start;

    SIZE_T memoryAfter = getMemoryUsageKB();
    SIZE_T additionalMemoryUsed = memoryAfter - memoryBefore;

    cout << "Number of swaps: " << swapCount << endl;
    cout << "Number of comparisons: " << comparisonCount << endl;
    cout << "Running time: " << duration.count() << " ms" << endl;
    cout << "Memory usage before sorting: " << memoryBefore << " KB" << endl;
    cout << "Memory usage after sorting: " << memoryAfter << " KB" << endl;
    cout << "Additional memory used by insertion sort: " << additionalMemoryUsed << " KB" << endl;

    return 0;
}
