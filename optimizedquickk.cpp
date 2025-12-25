#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <iomanip>

using namespace std;

int swaps = 0;
int comparisons = 0;

void swap_elements(int& a, int& b) {
    if (&a != &b) { // Avoid unnecessary swaps
        int temp = a;
        a = b;
        b = temp;
        swaps++;
    }
}

int median_of_three(vector<int>& arr, int low, int high) {
    int mid = low + (high - low) / 2;
    if (arr[low] > arr[mid]) swap_elements(arr[low], arr[mid]);
    if (arr[low] > arr[high]) swap_elements(arr[low], arr[high]);
    if (arr[mid] > arr[high]) swap_elements(arr[mid], arr[high]);
    return arr[mid]; // Return the median element as the pivot
}

int partition(vector<int>& arr, int low, int high) {
    int pivot = median_of_three(arr, low, high); // Optimized pivot selection
    int i = low - 1;
    int j = high + 1;

    while (true) {
        // Move i to the right as long as arr[i] < pivot
        do {
            i++;
            comparisons++; // Comparison count
        } while (arr[i] < pivot);

        // Move j to the left as long as arr[j] > pivot
        do {
            j--;
            comparisons++; // Comparison count
        } while (arr[j] > pivot);

        if (i >= j) return j;

        swap_elements(arr[i], arr[j]); // Swap elements on the wrong side of the pivot
    }
}

void insertion_sort(vector<int>& arr, int low, int high) {
    for (int i = low + 1; i <= high; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= low && arr[j] > key) {
            comparisons++; // Comparison count
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void quick_sort(vector<int>& arr, int low, int high) {
    while (low < high) {
        if (high - low <= 10) { // Hybrid sorting: switch to insertion sort for small subarrays
            insertion_sort(arr, low, high);
            break;
        } else {
            int pivot_index = partition(arr, low, high);
            if (pivot_index - low < high - pivot_index) {
                quick_sort(arr, low, pivot_index);
                low = pivot_index + 1;
            } else {
                quick_sort(arr, pivot_index + 1, high);
                high = pivot_index;
            }
        }
    }
}

SIZE_T getMemoryUsage() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024; // Convert to KB
    }
    return 0;
}

void analyze_sorting(vector<int>& arr) {
    swaps = 0;
    comparisons = 0;

    SIZE_T mem_before = getMemoryUsage();
    auto start_time = chrono::high_resolution_clock::now();

    quick_sort(arr, 0, arr.size() - 1);

    auto end_time = chrono::high_resolution_clock::now();
    SIZE_T mem_after = getMemoryUsage();

    double duration = chrono::duration<double, milli>(end_time - start_time).count();

    cout << "Input Size: " << arr.size() << endl;
    cout << "Execution Time: " << fixed << setprecision(3) << duration << " milliseconds" << endl;
    cout << "Number of Swaps: " << swaps << endl;
    cout << "Number of Comparisons: " << comparisons << endl;
    cout << "Memory Usage Before: " << mem_before << " KB" << endl;
    cout << "Memory Usage After: " << mem_after << " KB" << endl;
    cout << "Memory Change: " << (mem_after - mem_before) << " KB" << endl;
    cout << string(30, '-') << endl;
}

int main() {
    string filename;
    cout << "Enter the input file name: ";
    cin >> filename;

    ifstream input_file(filename);
    if (!input_file) {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    int size;
    input_file >> size;

    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        input_file >> arr[i];
    }

    input_file.close();

    analyze_sorting(arr);

    return 0;
}
