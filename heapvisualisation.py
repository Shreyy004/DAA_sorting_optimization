import matplotlib.pyplot as plt

# Data for the optimized heap sort
file_sizes = [100, 500, 1000]
optimized_times = [0.003, 0.015, 0.033]  # In milliseconds

# Data for the standard heap sort
standard_times = [0.003, 0.012, 0.027]  # In milliseconds

# Create the plot
plt.figure(figsize=(10, 6))
plt.plot(file_sizes, optimized_times, marker='o', linestyle='-', color='b', label='Optimized Heap Sort')
plt.plot(file_sizes, standard_times, marker='o', linestyle='--', color='r', label='Standard Heap Sort')

# Adding labels and title
plt.xlabel('Input File Size (Number of Elements)')
plt.ylabel('Execution Time (Milliseconds)')
plt.title('Execution Time Comparison of Heap Sort Implementations')
plt.legend()
plt.grid(True)

# Show the plot
plt.savefig('heap_sort_comparison.png')  # Save the plot as a PNG file
plt.show()  # Display the plot
