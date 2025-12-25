#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <windows.h>
#include <psapi.h>
#include <iomanip>
#include <fstream>

using namespace std;

// Counting sort used in Radix Sort
void counting_sort(vector<int>& arr, int exp, vector<int>& output) {
    int n = arr.size();
    vector<int> count(10, 0);

    // Count occurrences of digits
    for (int num : arr) {
        int digit = (num / exp) % 10;
        count[digit]++;
    }

    // Calculate cumulative count
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    // Build the output array
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        output[--count[digit]] = arr[i];
    }
}

// Radix Sort function
void radix_sort(vector<int>& arr) {
    if (arr.empty()) return;

    int max_val = *max_element(arr.begin(), arr.end());
    vector<int> output(arr.size());

    for (int exp = 1; max_val / exp > 0; exp *= 10) {
        counting_sort(arr, exp, output);
        // After counting_sort, swap arr and output
        swap(arr, output);
    }
}

// Get memory usage in KB
SIZE_T get_memory_usage() {
    PROCESS_MEMORY_COUNTERS pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize / 1024;
    }
    return 0;
}

int main() {
    string filename;
    cout << "Enter the input file name: ";
    cin >> filename;

    ifstream input_file(filename, ios::in | ios::binary);
    if (!input_file) {
        cerr << "Error: Cannot open file " << filename << endl;
        return 1;
    }

    int n;
    input_file >> n;

    if (n <= 0) {
        cerr << "Number of elements must be positive." << endl;
        return 1;
    }

    vector<int> arr(n);
    for (int& num : arr) {
        input_file >> num;
    }

    input_file.close();

    SIZE_T mem_before = get_memory_usage();
    auto start_time = chrono::high_resolution_clock::now();

    radix_sort(arr);

    auto end_time = chrono::high_resolution_clock::now();
    SIZE_T mem_after = get_memory_usage();

    auto duration = chrono::duration_cast<chrono::microseconds>(end_time - start_time);
    float duration_in_milliseconds = duration.count() / 1000.0;

    cout << fixed << setprecision(3);
    cout << "Total running time: " << duration_in_milliseconds << " milliseconds" << endl;
    cout << "No Swaps" << endl;
    cout << "No Comparisons" << endl;  // Radix sort doesn't use swaps or comparisons directly
    cout << "Memory usage before sorting: " << mem_before << " KB" << endl;
    cout << "Memory usage after sorting: " << mem_after << " KB" << endl;
    cout << "Memory change: " << (mem_after - mem_before) << " KB" << endl;

    return 0;
}
