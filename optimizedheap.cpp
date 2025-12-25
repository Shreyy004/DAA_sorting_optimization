#include <iostream>
#include <vector>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <iomanip>
#include <fstream>

using namespace std;

int heap_swaps = 0;
int heap_comparisons = 0;

// Optimized heapify function
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;

    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n) {
            heap_comparisons++;
            if (arr[left] > arr[largest]) {
                largest = left;
            }
        }

        if (right < n) {
            heap_comparisons++;
            if (arr[right] > arr[largest]) {
                largest = right;
            }
        }

        if (largest != i) {
            swap(arr[i], arr[largest]);
            heap_swaps++;
            i = largest;  // Update i to largest to continue heapifying
        } else {
            break;  // No more swaps needed, exit loop
        }
    }
}


// Heap Sort
void heap_sort(vector<int>& arr) {
    int n = arr.size();

    // Build max heap
    for (int i = n / 2 - 1; i >= 0; --i) {
        heapify(arr, n, i);
    }

    // Extract elements from heap
    for (int i = n - 1; i > 0; --i) {
        // Move current root to end
        swap(arr[0], arr[i]);
        heap_swaps++;
        // Heapify the reduced heap
        heapify(arr, i, 0);
    }
}

// Function to get memory usage
SIZE_T getMemoryUsage() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024; // Convert to KB
    }
    return 0;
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

    int n;
    input_file >> n;

    if (n <= 0) {
        cerr << "Error: The number of elements must be positive." << endl;
        return 1;
    }

    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        input_file >> arr[i];
    }

    input_file.close();

    SIZE_T mem_before = getMemoryUsage();
    auto start_time = chrono::high_resolution_clock::now();

    heap_sort(arr);

    auto end_time = chrono::high_resolution_clock::now();
    SIZE_T mem_after = getMemoryUsage();

    auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
    double duration_in_milliseconds = duration.count() / 1000.0;

    cout << fixed << setprecision(6);
    cout << "Total running time: " << duration_in_milliseconds << " milliseconds" << endl;
    cout << "Memory usage before sorting: " << mem_before << " KB" << endl;
    cout << "Memory usage after sorting: " << mem_after << " KB" << endl;
    cout << "Memory change: " << (mem_after - mem_before) << " KB" << endl;
    cout << "Total swaps: " << heap_swaps << endl;
    cout << "Total comparisons: " << heap_comparisons << endl;

    return 0;
}