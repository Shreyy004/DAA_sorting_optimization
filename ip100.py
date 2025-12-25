import matplotlib.pyplot as plt

# Data for original and optimized versions
algorithms = ['Bucket', 'Quick', 'Radix', 'Heap', 'Merge']

# Execution times for original and optimized
execution_time_original = [0.0023, 0.00109, 0.0014, 0.0003, 0.00019692]
execution_time_optimized = [0.0020, 0.0005, 0.0010, 0.0003, 0.000004]

# Number of swaps for original and optimized
swaps_original = [98, 311, 0, 100, 672]
swaps_optimized = [197, 196, 0, 99, 0]

# Number of comparisons for original and optimized
comparisons_original = [195, 718, 0, 300, 448]
comparisons_optimized = [294, 422, 0, 294, 197]

# Memory change (in KB) for original and optimized
memory_change_original = [0, 12, 12, 12, 12]
memory_change_optimized = [0, 12, 12, 12, 12]

# Plot Execution Time
plt.figure(figsize=(10, 6))
plt.plot(algorithms, execution_time_original, marker='o', label='Original', color='b')
plt.plot(algorithms, execution_time_optimized, marker='o', label='Optimized', color='g')
plt.title('Execution Time: Original vs Optimized')
plt.xlabel('Sorting Algorithm')
plt.ylabel('Execution Time (ms)')
plt.grid(True)
plt.legend()
plt.show()

# Plot Number of Swaps
plt.figure(figsize=(10, 6))
plt.plot(algorithms, swaps_original, marker='o', label='Original', color='b')
plt.plot(algorithms, swaps_optimized, marker='o', label='Optimized', color='g')
plt.title('Number of Swaps: Original vs Optimized')
plt.xlabel('Sorting Algorithm')
plt.ylabel('Number of Swaps')
plt.grid(True)
plt.legend()
plt.show()

# Plot Number of Comparisons
plt.figure(figsize=(10, 6))
plt.plot(algorithms, comparisons_original, marker='o', label='Original', color='b')
plt.plot(algorithms, comparisons_optimized, marker='o', label='Optimized', color='g')
plt.title('Number of Comparisons: Original vs Optimized')
plt.xlabel('Sorting Algorithm')
plt.ylabel('Number of Comparisons')
plt.grid(True)
plt.legend()
plt.show()

# Plot Memory Change
plt.figure(figsize=(10, 6))
plt.plot(algorithms, memory_change_original, marker='o', label='Original', color='b')
plt.plot(algorithms, memory_change_optimized, marker='o', label='Optimized', color='g')
plt.title('Memory Usage Change: Original vs Optimized')
plt.xlabel('Sorting Algorithm')
plt.ylabel('Memory Change (KB)')
plt.grid(True)
plt.legend()
plt.show()
