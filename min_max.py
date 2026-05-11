from multiprocessing import Pool

arr = [10, 20, 30, 40, 50, 60, 70, 80]

# Functions
def find_sum(data):
    return sum(data)

def find_min(data):
    return min(data)

def find_max(data):
    return max(data)

# Divide array into 2 parts
mid = len(arr) // 2
parts = [arr[:mid], arr[mid:]]

# Create parallel workers
with Pool(2) as p:

    # Parallel Sum
    partial_sums = p.map(find_sum, parts)
    total_sum = sum(partial_sums)

    # Parallel Min
    partial_mins = p.map(find_min, parts)
    total_min = min(partial_mins)

    # Parallel Max
    partial_maxs = p.map(find_max, parts)
    total_max = max(partial_maxs)

# Average
average = total_sum / len(arr)

# Output
print("Sum =", total_sum)
print("Min =", total_min)
print("Max =", total_max)
print("Average =", average)
