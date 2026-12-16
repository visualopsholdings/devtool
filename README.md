# devtool
A tool for issuing development commands meant to be used inside and AI agent.

## to build

```
cmake -S . -B build
cmake --build build
ctest --test-dir build
```

## to run it

You will get back the JSON from devrunner.

### get a list of all commands

```
../devtool help
```

### exeecute a single command.

```
../devtool cmd
```

