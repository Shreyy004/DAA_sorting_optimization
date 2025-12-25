import matplotlib.pyplot as plt

# Data for optimized heap sort
sizes_optimized = [100, 500, 1000]
execution_time_optimized = [0.005, 0.026, 0.040]
swaps_optimized = [196, 1482, 3465]
comparisons_optimized = [422, 3092, 7187]
memory_change_optimized = [12, 12, 12]

# Data for original heap sort
sizes_original = [100, 500, 1000]
execution_time_original = [0.0069, 0.0532, 0.0781]
swaps_original = [309, 2021, 4541]
comparisons_original = [718, 4542, 10082]
memory_change_original = [12, 12, 12]

plt.figure(figsize=(12, 8))

# Plot Execution Time
plt.subplot(2, 2, 1)
plt.plot(sizes_optimized, execution_time_optimized, marker='o', label='Optimized')
plt.plot(sizes_original, execution_time_original, marker='o', label='Original', linestyle='--')
plt.xlabel('Input Size')
plt.ylabel('Execution Time (ms)')
plt.title('Execution Time vs Input Size')
plt.legend()
plt.grid(True)

# Plot Number of Swaps
plt.subplot(2, 2, 2)
plt.plot(sizes_optimized, swaps_optimized, marker='o', label='Optimized')
plt.plot(sizes_original, swaps_original, marker='o', label='Original', linestyle='--')
plt.xlabel('Input Size')
plt.ylabel('Number of Swaps')
plt.title('Number of Swaps vs Input Size')
plt.legend()
plt.grid(True)

# Plot Number of Comparisons
plt.subplot(2, 2, 3)
plt.plot(sizes_optimized, comparisons_optimized, marker='o', label='Optimized')
plt.plot(sizes_original, comparisons_original, marker='o', label='Original', linestyle='--')
plt.xlabel('Input Size')
plt.ylabel('Number of Comparisons')
plt.title('Number of Comparisons vs Input Size')
plt.legend()
plt.grid(True)

# Plot Memory Usage Change
plt.subplot(2, 2, 4)
plt.plot(sizes_optimized, memory_change_optimized, marker='o', label='Optimized')
plt.plot(sizes_original, memory_change_original, marker='o', label='Original', linestyle='--')
plt.xlabel('Input Size')
plt.ylabel('Memory Change (KB)')
plt.title('Memory Usage Change vs Input Size')
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()
