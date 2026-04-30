import { performance } from 'node:perf_hooks';

import { bubbleSort } from './bubbleSort.js';
import { quickSort } from './quickSort.js';
import { mergeSort } from './mergeSort.js';
import { heapSort } from './heapSort.js';
import { radixSort } from './radixSort.js';

const data = [170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101];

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
  console.log(`${name}: ${elapsed.toFixed(3)} ms`);
}
