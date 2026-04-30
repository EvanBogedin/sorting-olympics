# Sorting Olympics

This project benchmarks sorting implementations across multiple languages and provides a single Python runner (`main.py`) to execute them all.

## Prerequisites

Install the following tools so every language can run:

- Python 3 (`python3`)
- Node.js (`node`)
- C compiler (`gcc` recommended)
- C++ compiler (`g++` recommended)
- Java JDK (`javac` and `java`)

## Project layout

- `python/benchmark.py` — Python benchmark (all algorithms in one file)
- `javascript/benchmark.js` — JavaScript benchmark (all algorithms in one file)
- `cpp/*.cpp` + `cpp/main.cpp` — C++ benchmark executable source
- `java/*.java` — Java benchmark sources
- `main.py` — orchestrates all benchmarks

## Build steps for languages that require compilation

`main.py` only runs C++ and Java if these compiled artifacts exist:

- `c/main` (C executable)
- `cpp/main` (C++ executable)
- `java/SortingBenchmark.class` (Java class file)

### Compile C

From the repository root:

```bash
gcc -std=c11 -O2 c/main.c -o c/main
```

### Compile C++

From the repository root:

```bash
g++ -std=c++17 -O2 \
  cpp/main.cpp cpp/bubble_sort.cpp cpp/quick_sort.cpp cpp/merge_sort.cpp cpp/heap_sort.cpp cpp/radix_sort.cpp \
  -o cpp/main
```

### Compile Java

From the repository root:

```bash
javac java/*.java
```

This produces `java/SortingBenchmark.class` and other `.class` files under `java/`.

## Run everything with one command

From the repository root:

```bash
python3 main.py
```

`main.py` will:

1. Run `python/benchmark.py`
2. Run `javascript/benchmark.js`
3. Run C benchmark **only if** `c/main` exists
4. Run C++ benchmark **only if** `cpp/main` exists
5. Run Java benchmark **only if** `java/SortingBenchmark.class` exists

If C/C++/Java are not compiled, `main.py` prints a skip message for those steps.
