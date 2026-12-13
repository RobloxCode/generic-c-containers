# generic-c-containers

Header-only, type-safe generic data structures for C99, built with macros.

## Containers

| Header | Structure | Define with |
|---|---|---|
| `queue.h` | FIFO queue (growable ring buffer) | `QUEUE_DEFINE(T, Name)` |
| `vector.h` | Dynamic array | `VEC_DEFINE(T, Name)` |
| `tree.h` | Binary search tree (unbalanced) | `TREE_DEFINE(T, TreeName, NodeName)` |

## Installation

There is nothing to build or link. Each header is self-contained, so copy the one you need from `include/genccontainers/` into your project and include it:

```c
#include "queue.h"
```

The documentation for each container is in the comment at the top of its header.

