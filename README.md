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

The program reads the `filename.txt` file, which describes the graph.

## File format

#nodes
...
#start
...
#end
...
#links
...
```

## How it works

The path is represented as a graph: **nodes** are the points of the path and 
**links** are the passages between them. The algorithm looks for the shortest 
path between the start node and the end node.