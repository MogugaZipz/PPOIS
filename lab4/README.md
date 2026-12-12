# Lab 4 — Generic Programming: Sorting and Containers

Variant 9. Two mandatory parts:

* **Task 1 — sorting**: generic `librarySort` (library sort — insertion
  into a gapped buffer) and `spreadSort` (spreadsort — sample-based
  bucket distribution) implemented as function templates over random
  access iterator ranges. They sort plain C arrays and standard dynamic
  collections (`std::vector`) of any built-in or user-defined element
  type; the order is chosen by a comparator functor or lambda, with an
  ascending-order overload that uses `std::less<>`.
* **Task 2 — graph container**: `Graph<T>`, a generic undirected graph
  container in the orthogonal adjacency list structure, with a full
  iterator catalogue (bidirectional, const, reverse and const-reverse
  modifications), comparison operators, deep copy assignment and
  exception-based error handling.

## Task 1 — Sorting

| Function | Complexity | Notes |
| --- | --- | --- |
| `sorting::librarySort(first, last[, compare])` | O(n log n) amortized | gapped insertion with binary search, rebalancing at power-of-2 thresholds |
| `sorting::spreadSort(first, last[, compare])` | O(n log(n / k)) average | 8 samples → bucket boundaries, recursive buckets, insertion sort fallback |

Both algorithms accept a pair of random access iterators, so the same
template works with a plain array (`librarySort(array, array + size)`)
and with `std::vector` (`librarySort(values.begin(), values.end())`).
A user-defined element type is demonstrated with `demo::Song`, which
provides `operator<` and `operator==`; the console menu also sorts
songs by lambda comparators (by duration, ascending and descending).

`librarySort` keeps the values in a buffer of `2n + 1` slots: the
insertion position is found by a binary search over a monotone
predicate, the chain is shifted into the nearest hole, and when the
number of inserted elements reaches the next power of two the buffer
is rebalanced into an even spread. `spreadSort` samples the range,
sorts the samples and distributes the values into `9` buckets with
`std::lower_bound`; short or degenerate buckets (including buckets of
all-equal elements) fall back to insertion sort, which guarantees
termination of the recursion.

## Task 2 — Undirected graph container

`graph::Graph<T>` stores vertex values of any type `T` in the
orthogonal adjacency list structure: the vertex list and the global
edge list are both doubly linked, and each edge node is included into
two doubly linked lists of incident edges — one per endpoint — through
cross pairs of links. The internal representation is completely
hidden: only methods and iterators are public.

Semantics decisions (documented for the defense):

* loops (an edge `v -- v`) are rejected — a simple graph is stored,
  `InvalidDataException`;
* parallel edges are rejected with `DuplicateEdgeException`;
* a vertex value is unique — `addVertex` of an existing value throws
  `DuplicateVertexException`;
* an edge is **incident** to a vertex if the vertex is one of its two
  ends, so the incident-edge iterator walks the vertex's own incident
  list;
* vertices **adjacent** to a given vertex are the other ends of its
  incident edges;
* `degree(v)` is the number of incident edges, stored directly in the
  vertex node and returned in O(1);
* `edgeDegree(u, v)` is the number of distinct vertices at the ends of
  the edge: always 2, because loops are forbidden;
* equality (`operator==`) compares vertex and edge sets regardless of
  insertion order; the ordering operators compare the sorted sequences
  of vertices, then edges, lexicographically;
* erasing by iterator returns the iterator to the following element,
  as the standard containers do.

### Iterator catalogue

Every family exists in four modifications — plain, const (`c…`),
reverse (`r…`) and const-reverse (`cr…`). Reverse modifications are
built with the generic adapter `std::reverse_iterator`, the same
technique the standard library uses.

| Family | Category | Dereference | Methods |
| --- | --- | --- | --- |
| Vertex | bidirectional | `T&` / `const T&` | `verticesBegin/End`, `cVerticesBegin/End`, `rVerticesBegin/End`, `crVerticesBegin/End` |
| All edges | bidirectional | `Edge<T>` by value | `edgesBegin/End`, `cEdgesBegin/End`, `rEdgesBegin/End`, `crEdgesBegin/End` |
| Edges incident to a vertex | bidirectional | `Edge<T>` by value | `incidentEdgesBegin/End(v)`, `c…`, `r…`, `cr…` |
| Vertices adjacent to a vertex | bidirectional | `T&` / `const T&` | `adjacentBegin/End(v)`, `c…`, `r…`, `cr…` |

The orthogonal structure is doubly linked in every list, so increment
and decrement of every iterator are O(1) — this is the structural
advantage of the orthogonal adjacency list over the singly linked
Wirth structure.

Edge iterators dereference to `Edge<T>`, a pair-of-values wrapper
around `std::pair<T, T>` semantics with `first()` and `second()`
accessors. The pair is normalized (the smaller endpoint first), so
`Edge{a, b} == Edge{b, a}`.

### Requirements on T

* default constructor — the nodes store values by value;
* `operator==` — presence checks and equality;
* `operator<` — edge normalization and graph ordering operators;
* `operator<<` — printing (only if the graph is printed).

### Exceptions

| Class | Thrown when |
| --- | --- |
| `GraphException` | base class of the hierarchy |
| `InvalidDataException` | `addEdge` of a loop |
| `DuplicateVertexException` | `addVertex` of an existing value |
| `DuplicateEdgeException` | `addEdge` of an existing edge |
| `VertexNotFoundException` | operation on a missing vertex |
| `EdgeNotFoundException` | operation on a missing edge |
| `IteratorException` | dereference or movement past the range bounds |

## Design notes

* **Rule of five.** Deep copy constructor (rebuilds the graph through
  `addVertex`/`addEdge` over the source iterators), copy assignment
  (copy-and-swap), move constructor, move assignment and destructor
  are all defined; a moved-from graph is left empty.
* **One edge node, two incident lists.** The same edge node is linked
  into the incident lists of both of its endpoints; the iterator step
  picks the correct link pair by the node's own relation to the vertex
  (`first` or `second`), which keeps both traversals and removal O(1).
* **Degree as a stored counter.** `degree()` reads the counter instead
  of walking the incident list; every `addEdge`/`removeEdge` updates
  it on both endpoints.
* **Reverse as a generic adapter.** No hand-written reverse iterators:
  `std::reverse_iterator` wraps any of the bidirectional iterators,
  which is the STL concept the task refers to.
* **`operator<<` through iterators and `std::for_each`.** Text
  representation never touches the internal structure: it composes
  `cVerticesBegin/End` and `cEdgesBegin/End` with the generic
  `std::for_each` algorithm.
* **Header-only templates.** Sorting functions, `Edge`, the iterators
  and `Graph` are templates defined in headers; non-template code
  (`Song`, exceptions) lives in `src/` and builds into `lab4_core`.

## Structure

    lab4/
      include/
        sorting/   librarySort, spreadSort
        demo/      Song, the user-defined sort element
        graph/     Graph, Edge, iterators, exceptions, orthogonal nodes
      src/         non-template implementations
      app/         console menu (separated from the domain)
      tests/       GoogleTest suites

## Build

```sh
cmake -S lab4 -B build
cmake --build build
./build/lab4_app
```

## Tests

```sh
ctest --test-dir build --output-on-failure
```

117 unit tests: sorting of arrays, vectors, strings, songs and
comparator orders, including all-equal and pre-sorted degenerate
inputs; graph operations, copies, moves, comparisons and printing;
every iterator family in all four modifications, erase by iterator,
and generic algorithms (`std::for_each`, `std::count_if`,
`std::distance`, `std::find_if`) over the iterators.

## Coverage

```sh
cmake -S lab4 -B build-cov -DENABLE_COVERAGE=ON
cmake --build build-cov
ctest --test-dir build-cov
gcovr --root . --filter 'lab4/include/' --filter 'lab4/src/' --print-summary build-cov
```

The CI threshold is 90% line coverage; the current result is 99.7%
lines, 97.9% functions (the console application is run once as a smoke
test, so its template instantiations are counted as well).

## Static analysis

```sh
cppcheck --enable=warning,style --error-exitcode=1 \
         --suppress=missingIncludeSystem -I lab4/include \
         lab4/src lab4/app lab4/tests
```

## Sanitizers

```sh
cmake -S lab4 -B build-asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -g"
cmake --build build-asan
ctest --test-dir build-asan --output-on-failure
```

## Console menu

Sorting commands read numbers until an empty line; graph commands
take integer vertex values.

```
> library
Введите числа через пробел (пустая строка — конец): 5 3 1 4 2
Отсортированный массив: 1 2 3 4 5
> songs
library sort по длительности (лямбда-компаратор):
  Кукла колдуна (214 сек.)
  Ветер зовёт (225 сек.)
  Группа крови (286 сек.)
  Полковнику никто не пишет (292 сек.)
> addv 1
Вершина добавлена
> addv 2
Вершина добавлена
> adde 1 2
Ребро добавлено
> edges
Рёбра: (1 -- 2)
> incident 2
Инцидентные рёбра: (1 -- 2)
> adjacent 1
Смежные вершины: 2
> print
Graph{vertices: [1 2 ]; edges: [1 -- 2 ]}
> copy
Копия создана через operator= и дополнена вершиной 1000
Копия равна оригиналу: нет
Оригинал меньше изменённой копии: да
Вершин в оригинале не изменилось: 2
> erasei 0
Вершина удалена по итератору
Вершины: 2
> exit
```
