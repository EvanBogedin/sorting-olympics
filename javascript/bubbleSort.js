export function bubbleSort(values) {
  const arr = [...values];
  const n = arr.length;

  for (let i = 0; i < n; i += 1) {
    let swapped = false;

    for (let j = 0; j < n - i - 1; j += 1) {
      if (arr[j] > arr[j + 1]) {
        [arr[j], arr[j + 1]] = [arr[j + 1], arr[j]];
        swapped = true;
      }
    }

    if (!swapped) {
      break;
    }
  }

  return arr;
}
