#include <iostream>
#include <vector>
#include <chrono> // for measuring execution time
#include <fstream> // for file input
#include <windows.h> // for Windows API
#include <psapi.h> // for GetProcessMemoryInfo
#include <iomanip> // for controlling floating point output precision

using namespace std;

int mergesort_comparisons = 0; // Global comparison counter

// Function to use Insertion Sort for small subarrays (improves performance for small inputs)
void insertionSort(vector<int>& arr, int low, int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
            mergesort_comparisons++; // Count comparison for each inner loop condition
        }
        arr[j + 1] = key;
    }
}

// Merge function using a single auxiliary array (reducing memory allocations)
void merge(vector<int>& arr, vector<int>& temp, int low, int mid, int high) {
    int left = low, right = mid + 1, k = low;

    while (left <= mid && right <= high) {
        mergesort_comparisons++; // Increment comparisons count
        if (arr[left] <= arr[right]) {
            temp[k++] = arr[left++];
        } else {
            temp[k++] = arr[right++];
        }
    }

    // Copy remaining elements of left and right subarrays
    while (left <= mid) {
        temp[k++] = arr[left++];
    }
    while (right <= high) {
        temp[k++] = arr[right++];
    }

    // Copy the merged result back to the original array
    for (int i = low; i <= high; i++) {
        arr[i] = temp[i];
    }
}

// Modified Merge Sort with an insertion sort for small arrays
void mergesort(vector<int>& arr, vector<int>& temp, int low, int high) {
    const int THRESHOLD = 32;  // Threshold for switching to insertion sort

    if (high - low <= THRESHOLD) {
        insertionSort(arr, low, high);  // Use insertion sort for small arrays
        return;
    }

    if (low < high) {
        int mid = low + (high - low) / 2;
        mergesort(arr, temp, low, mid);
        mergesort(arr, temp, mid + 1, high);
        merge(arr, temp, low, mid, high);
    }
}

// Function to get current memory usage (in KB)
SIZE_T getMemoryUsage() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024; // Memory usage in KB
    }
    return 0;
}

int main() {
    string file_name;
    
    // Prompt the user to enter the input file name
    cout << "Enter the input file name: ";
    cin >> file_name;

    ifstream input_file(file_name);
    if (!input_file.is_open()) {
        cout << "Error: Could not open the file " << file_name << "!" << endl;
        return 1;
    }

    // Read input from the file
    int size;
    input_file >> size;
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        input_file >> arr[i];
    }
    input_file.close();

    // Reset comparison counter
    mergesort_comparisons = 0;

    // Auxiliary array for merging (allocated once)
    vector<int> temp(size);

    // Capture initial memory usage
    SIZE_T memory_before = getMemoryUsage();

    // Start time measurement
    auto start = chrono::high_resolution_clock::now();

    // Perform optimized Merge Sort
    mergesort(arr, temp, 0, arr.size() - 1);

    // End time measurement
    auto end = chrono::high_resolution_clock::now();
    chrono::duration<double> exec_time = end - start;

    // Capture final memory usage
    SIZE_T memory_after = getMemoryUsage();
    SIZE_T memory_change = memory_after - memory_before;

    // Output with fixed precision (6 decimal places)
    cout << fixed << setprecision(6);
    cout << "Execution Time: " << exec_time.count() << " seconds" << endl;
    cout << "Number of Comparisons: " << mergesort_comparisons << endl;
    cout << "Memory Usage Before: " << memory_before << " KB" << endl;
    cout << "Memory Usage After: " << memory_after << " KB" << endl;
    cout << "Memory Change: " << memory_change << " KB" << endl;

    return 0;
}
