# Lab 9: heaps, graphs and Dijkstra

- A templated `MinHeap<T>` stored in a vector, with sift up, sift down and an O(n) build from a vector.
- A weighted undirected `Graph` stored as an adjacency list.
- `shortestPath` runs Dijkstra from every entrance of the start building at once and stops at the first entrance of the destination it finishes. Old heap entries are skipped when they come off the heap instead of being updated in place.
- `nearestBuildings` in `campus.cpp` pushes every building into a min-heap by distance and pops the closest k. It handles k = 0 and k larger than the number of buildings.

This runs a campus map for San Jose State with 6,212 walkway points and 7,945 paths. Engineering Building to MacQuarrie Hall is 475 m, found in 0.43 ms. The course's graph checker passed 24 of 24 tests and the campus checker passed 11 of 11.

`campus.cpp` was provided by the course except for `nearestBuildings`. The starter shell of `graph.h` (the `Adjacent`, `Path` and `HeapNode` types) was also provided. I wrote the heap, the graph and the route search.

Try it on my site: [hu3yn.github.io](https://hu3yn.github.io/#projects)
