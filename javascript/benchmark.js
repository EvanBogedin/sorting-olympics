import { performance } from 'node:perf_hooks';

const data = [170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101];
const language = 'JavaScript';

const colorLanguage = '\x1b[1;33m';
const colorAlgorithm = '\x1b[1;36m';
const colorTime = '\x1b[1;32m';
const colorReset = '\x1b[0m';

function bubbleSort(arr) {
  for (let i = 0; i < arr.length; i += 1) {
    for (let j = 0; j < arr.length - i - 1; j += 1) {
      if (arr[j] > arr[j + 1]) {
        [arr[j], arr[j + 1]] = [arr[j + 1], arr[j]];
      }
    }
  }
  return arr;
}

function quickSort(arr) {
  if (arr.length <= 1) return arr;
  const pivot = arr[Math.floor(arr.length / 2)];
  const left = arr.filter((x) => x < pivot);
  const middle = arr.filter((x) => x === pivot);
  const right = arr.filter((x) => x > pivot);
  return [...quickSort(left), ...middle, ...quickSort(right)];
}

function mergeSort(arr) {
  if (arr.length <= 1) return arr;
  const mid = Math.floor(arr.length / 2);
  const left = mergeSort(arr.slice(0, mid));
  const right = mergeSort(arr.slice(mid));

  const merged = [];
  let i = 0;
  let j = 0;
  while (i < left.length && j < right.length) {
    if (left[i] <= right[j]) {
      merged.push(left[i]);
      i += 1;
    } else {
      merged.push(right[j]);
      j += 1;
    }
  }
  return [...merged, ...left.slice(i), ...right.slice(j)];
}

function heapSort(arr) {
  function heapify(n, i) {
    let largest = i;
    const left = 2 * i + 1;
    const right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) largest = left;
    if (right < n && arr[right] > arr[largest]) largest = right;

    if (largest !== i) {
      [arr[i], arr[largest]] = [arr[largest], arr[i]];
      heapify(n, largest);
    }
  }

  for (let i = Math.floor(arr.length / 2) - 1; i >= 0; i -= 1) heapify(arr.length, i);
  for (let i = arr.length - 1; i > 0; i -= 1) {
    [arr[0], arr[i]] = [arr[i], arr[0]];
    heapify(i, 0);
  }
  return arr;
}

function radixSort(arr) {
  function countingSort(exp) {
    const output = new Array(arr.length).fill(0);
    const count = new Array(10).fill(0);

    for (const value of arr) count[Math.floor(value / exp) % 10] += 1;
    for (let i = 1; i < 10; i += 1) count[i] += count[i - 1];

    for (let i = arr.length - 1; i >= 0; i -= 1) {
      const digit = Math.floor(arr[i] / exp) % 10;
      output[count[digit] - 1] = arr[i];
      count[digit] -= 1;
    }

    for (let i = 0; i < arr.length; i += 1) arr[i] = output[i];
  }

  const max = Math.max(...arr);
  for (let exp = 1; Math.floor(max / exp) > 0; exp *= 10) countingSort(exp);
  return arr;
}

const benchmarks = [
  ['Bubble Sort', bubbleSort],
  ['Quick Sort', quickSort],
  ['Merge Sort', mergeSort],
  ['Heap Sort', heapSort],
  ['Radix Sort', radixSort],
];

for (const [name, sorter] of benchmarks) {
  const input = [...data];
  const start = performance.now();
  sorter(input);
  const elapsed = performance.now() - start;
  console.log(
    `${colorLanguage}${language}${colorReset} | ${colorAlgorithm}${name}${colorReset}: ${colorTime}${elapsed.toFixed(3)} ms${colorReset}`,
  );
}
