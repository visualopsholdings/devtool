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
./devtool help
```

### exeecute a single command.

```
./devtool cmd
```

If the command has arguments, then just follow them after the command like this:

```
./devtool cmd msg="World"
```

You can find an example of the syntax for the command file in script/commands.json.

If you want to execute the command in a particular folder, then you can use:

```
./devtool --home=~/Dev showfiles"
```

## depends on

### Dict

https://github.com/visualopsholdings/dict

### Dates

https://github.com/visualopsholdings/dates

## Is used with

https://github.com/visualopsholdings/devrunner
