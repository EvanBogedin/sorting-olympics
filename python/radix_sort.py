def radix_sort(arr):
    if len(arr) == 0:
        return arr

    # Find the maximum number to know the number of digits
    max_num = max(arr)
    exp = 1  # exponent: 1 → ones, 10 → tens, 100 → hundreds...

    while max_num // exp > 0:
        counting_sort_by_digit(arr, exp)
        exp *= 10

    return arr


def counting_sort_by_digit(arr, exp):
    n = len(arr)
    output = [0] * n
    count = [0] * 10  # digits 0–9

    # Count occurrences of each digit
    for num in arr:
        digit = (num // exp) % 10
        count[digit] += 1

    # Convert count[] so it contains actual positions
    for i in range(1, 10):
        count[i] += count[i - 1]

    # Build output array (iterate backwards to keep stability)
    for i in range(n - 1, -1, -1):
        digit = (arr[i] // exp) % 10
        output[count[digit] - 1] = arr[i]
        count[digit] -= 1

    # Copy back to original array
    for i in range(n):
        arr[i] = output[i]
