import matplotlib.pyplot as plt

# Data for optimized bucket sort
file_sizes = [100, 500, 1000]
optimized_swaps = [98, 498, 998]
optimized_comparisons = [195, 995, 1995]
optimized_running_times = [0.023, 0.048, 0.089]
optimized_memory_increase = [0, 4, 8]

# Data for original bucket sort
original_swaps = [197, 498, 998]
original_comparisons = [294, 995, 1995]
original_running_times = [0.03, 0.096, 0.142]
original_memory_increase = [0, 12, 32]

# Plotting number of swaps
plt.figure(figsize=(12, 8))
plt.plot(file_sizes, optimized_swaps, marker='o', linestyle='-', color='b', label='Optimized Swaps')
plt.plot(file_sizes, original_swaps, marker='o', linestyle='--', color='c', label='Original Swaps')
plt.title('Number of Swaps vs. Number of Elements')
plt.xlabel('Number of Elements')
plt.ylabel('Number of Swaps')
plt.legend()
plt.grid(True)
plt.show()

# Plotting number of comparisons
plt.figure(figsize=(12, 8))
plt.plot(file_sizes, optimized_comparisons, marker='o', linestyle='-', color='r', label='Optimized Comparisons')
plt.plot(file_sizes, original_comparisons, marker='o', linestyle='--', color='m', label='Original Comparisons')
plt.title('Number of Comparisons vs. Number of Elements')
plt.xlabel('Number of Elements')
plt.ylabel('Number of Comparisons')
plt.legend()
plt.grid(True)
plt.show()

# Plotting running time
plt.figure(figsize=(12, 8))
plt.plot(file_sizes, optimized_running_times, marker='o', linestyle='-', color='g', label='Optimized Running Time')
plt.plot(file_sizes, original_running_times, marker='o', linestyle='--', color='y', label='Original Running Time')
plt.title('Running Time vs. Number of Elements')
plt.xlabel('Number of Elements')
plt.ylabel('Running Time (ms)')
plt.legend()
plt.grid(True)
plt.show()

# Plotting additional memory used
plt.figure(figsize=(12, 8))
plt.plot(file_sizes, optimized_memory_increase, marker='o', linestyle='-', color='purple', label='Optimized Memory Increase')
plt.plot(file_sizes, original_memory_increase, marker='o', linestyle='--', color='orange', label='Original Memory Increase')
plt.title('Additional Memory Used vs. Number of Elements')
plt.xlabel('Number of Elements')
plt.ylabel('Additional Memory Used (KB)')
plt.legend()
plt.grid(True)
plt.show()
