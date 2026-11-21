# Pathfinding

Pathfinding algorithm written in C, based on a graph of nodes.

## Requirements

- `gcc`
- `make`

## Build

```bash
make        # build the project
make clean  # remove the executable
make re     # remove and rebuild everything
```

## Usage

```bash
./pathfinding
```

The program reads the `labyrinth.txt` file, which describes the graph.

## File format

```
#nodes
...
#links
...
```

## How it works

The labyrinth is represented as a graph: **nodes** are the points of the labyrinth and **links** are the passages between them. The algorithm looks for a path between the start node and the end node.