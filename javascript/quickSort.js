export function quickSort(values) {
  if (values.length <= 1) {
    return [...values];
  }

  const pivot = values[Math.floor(values.length / 2)];
  const left = values.filter((value) => value < pivot);
  const middle = values.filter((value) => value === pivot);
  const right = values.filter((value) => value > pivot);

  return [...quickSort(left), ...middle, ...quickSort(right)];
}
