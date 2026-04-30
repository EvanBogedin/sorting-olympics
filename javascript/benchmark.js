import { performance } from 'node:perf_hooks';

import { bubbleSort } from './bubbleSort.js';
import { quickSort } from './quickSort.js';
import { mergeSort } from './mergeSort.js';
import { heapSort } from './heapSort.js';
import { radixSort } from './radixSort.js';

const data = [170, 45, 75, 90, 802, 24, 2, 66, 11, 42, 7, 39, 58, 13, 5, 101];
const language = 'JavaScript';

const colorLanguage = '\x1b[1;33m';
const colorAlgorithm = '\x1b[1;36m';
const colorTime = '\x1b[1;32m';
const colorReset = '\x1b[0m';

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
