def heap_sort(arr):
    n = len(arr)

    # Build a max heap
    for i in range(n // 2 - 1, -1, -1):
        heapify(arr, n, i)

    # Extract elements one by one
    for i in range(n - 1, 0, -1):
        arr[i], arr[0] = arr[0], arr[i]  # move current root to end
        heapify(arr, i, 0)

    return arr


def heapify(arr, heap_size, root_index):
    largest = root_index
    left = 2 * root_index + 1
    right = 2 * root_index + 2

    # Check if left child exists and is larger
    if left < heap_size and arr[left] > arr[largest]:
        largest = left

    # Check if right child exists and is larger
    if right < heap_size and arr[right] > arr[largest]:
        largest = right

    # If root isn't largest, swap and continue heapifying
    if largest != root_index:
        arr[root_index], arr[largest] = arr[largest], arr[root_index]
        heapify(arr, heap_size, largest)
