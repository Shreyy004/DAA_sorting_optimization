import matplotlib.pyplot as plt

# Input sizes
input_sizes = [100, 500, 1000]

# Original Heap Sort data
original_execution_time = [0.003, 0.014, 0.027]
original_swaps = [100, 500, 1000]
original_comparisons = [300, 1500, 3000]
original_memory_change = [12, 12, 12]

# Optimized Heap Sort data
optimized_execution_time = [0.003, 0.014, 0.027]
optimized_swaps = [99, 499, 999]
optimized_comparisons = [250, 1190, 2350]
optimized_memory_change = [12, 12, 12]

# Plot Execution Time
plt.figure(figsize=(10, 6))
plt.plot(input_sizes, original_execution_time, marker='o', label='Original', color='b')
plt.plot(input_sizes, optimized_execution_time, marker='o', label='Optimized', color='g')
plt.title('Heap Sort Execution Time: Original vs Optimized')
plt.xlabel('Input Size')
plt.ylabel('Execution Time (ms)')
plt.grid(True)
plt.legend()
plt.show()

# Plot Number of Swaps
plt.figure(figsize=(10, 6))
plt.plot(input_sizes, original_swaps, marker='o', label='Original', color='b')
plt.plot(input_sizes, optimized_swaps, marker='o', label='Optimized', color='g')
plt.title('Heap Sort Number of Swaps: Original vs Optimized')
plt.xlabel('Input Size')
plt.ylabel('Number of Swaps')
plt.grid(True)
plt.legend()
plt.show()

# Plot Number of Comparisons
plt.figure(figsize=(10, 6))
plt.plot(input_sizes, original_comparisons, marker='o', label='Original', color='b')
plt.plot(input_sizes, optimized_comparisons, marker='o', label='Optimized', color='g')
plt.title('Heap Sort Number of Comparisons: Original vs Optimized')
plt.xlabel('Input Size')
plt.ylabel('Number of Comparisons')
plt.grid(True)
plt.legend()
plt.show()

# Plot Memory Change
plt.figure(figsize=(10, 6))
plt.plot(input_sizes, original_memory_change, marker='o', label='Original', color='b')
plt.plot(input_sizes, optimized_memory_change, marker='o', label='Optimized', color='g')
plt.title('Heap Sort Memory Usage Change: Original vs Optimized')
plt.xlabel('Input Size')
plt.ylabel('Memory Change (KB)')
plt.grid(True)
plt.legend()
plt.show()
