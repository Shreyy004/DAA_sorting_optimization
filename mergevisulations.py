import pandas as pd
import matplotlib.pyplot as plt

# Data for optimized Merge Sort
data_optimized = {
    'InputSize': [100, 500, 1000],
    'ExecutionTime_Optimized': [0.000004, 0.000029, 0.000065],
    'Comparisons_Optimized': [197, 1499, 3502]
}

# Data for classic Merge Sort
data_classic = {
    'InputSize': [100, 500, 1000],
    'ExecutionTime_Classic': [0.00019692, 0.00082625, 0.00156581],
    'Comparisons_Classic': [448, 2762, 6033]
}

# Create DataFrames
df_optimized = pd.DataFrame(data_optimized)
df_classic = pd.DataFrame(data_classic)

# Merge DataFrames on 'InputSize'
df_combined = pd.merge(df_optimized, df_classic, on='InputSize')

# Print the combined DataFrame
print("Combined DataFrame:")
print(df_combined)

# Plot Input Size vs Execution Time
plt.figure(figsize=(12, 6))

plt.subplot(1, 2, 1)
plt.plot(df_combined['InputSize'], df_combined['ExecutionTime_Optimized'], label='Optimized Merge Sort', marker='o')
plt.plot(df_combined['InputSize'], df_combined['ExecutionTime_Classic'], label='Classic Merge Sort', marker='o')
plt.xlabel('Input Size')
plt.ylabel('Execution Time (seconds)')
plt.title('Input Size vs Execution Time')
plt.legend()
plt.grid(True)

# Plot Input Size vs Number of Comparisons
plt.subplot(1, 2, 2)
plt.plot(df_combined['InputSize'], df_combined['Comparisons_Optimized'], label='Optimized Merge Sort', marker='o')
plt.plot(df_combined['InputSize'], df_combined['Comparisons_Classic'], label='Classic Merge Sort', marker='o')
plt.xlabel('Input Size')
plt.ylabel('Number of Comparisons')
plt.title('Input Size vs Number of Comparisons')
plt.legend()
plt.grid(True)

plt.tight_layout()
plt.show()
