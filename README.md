# PlaCo C++ examples

This repository contains C++ examples demonstrating how to use the [PlaCo](https://github.com/Rhoban/placo). It is intended as a complement to the [PlaCo gallery](https://github.com/Rhoban/placo-examples) which contains exhaustive Python examples, and aims to help C++ users get started with PlaCo.

## Installation

First, you need to build PlaCo from source. Follow the instructions from the [PlaCo documentation](https://placo.readthedocs.io/en/latest/basics/installation_source.html). In the following, we will assume that you cloned PlaCo into `/path/to/placo`.

To use the dynamic library at runtime, you need to set the `LD_LIBRARY_PATH` environment variable to include the PlaCo library path. You can do this in your terminal session:

```bash 
export LD_LIBRARY_PATH=/path/to/placo/build/lib:$LD_LIBRARY_PATH
```

This will set the `LD_LIBRARY_PATH` for the current terminal session. If you open a new terminal, you will need to set it again. To set it permanently, you can add the line to your shell configuration file:

```bash
echo 'export LD_LIBRARY_PATH=/pathto/placo/build/lib:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc
```

## Running examples

You can build the examples using the provided `Makefile` by running the following command:

```bash
make
```

Then you can run an example, for instance the `6axis_basic` example, using:

```bash
./out/6axis_basic
```

You can replace `6axis_basic` with the name of any other example among the provided ones:
- `6axis_basic`: Basic usage of a 6-axis robot arm.
- ...