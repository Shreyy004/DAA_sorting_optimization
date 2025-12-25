import matplotlib.pyplot as plt

# Data for plotting
file_sizes = [100, 500, 1000]

# Running times (in milliseconds) for normal and optimized Radix Sort
normal_radix_times = [0.014, 0.032, 0.101]
optimized_radix_times = [0.010, 0.032, 0.055]

# Memory usage changes (in KB) for normal and optimized Radix Sort
normal_radix_memory = [12, 12, 12]
optimized_radix_memory = [12, 12, 12]

# Plotting Running Time
plt.figure(figsize=(12, 6))
plt.plot(file_sizes, normal_radix_times, marker='o', linestyle='-', color='b', label='Normal Radix Sort')
plt.plot(file_sizes, optimized_radix_times, marker='o', linestyle='--', color='g', label='Optimized Radix Sort')
plt.xlabel('Input Size')
plt.ylabel('Running Time (milliseconds)')
plt.title('Running Time Comparison')
plt.grid(True)
plt.legend()
plt.show()

# Plotting Memory Usage
plt.figure(figsize=(12, 6))
plt.plot(file_sizes, normal_radix_memory, marker='o', linestyle='-', color='b', label='Normal Radix Sort')
plt.plot(file_sizes, optimized_radix_memory, marker='o', linestyle='--', color='g', label='Optimized Radix Sort')
plt.xlabel('Input Size')
plt.ylabel('Memory Change (KB)')
plt.title('Memory Change Comparison')
plt.grid(True)
plt.legend()
plt.show()
