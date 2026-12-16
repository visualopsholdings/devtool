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

### get a list of all commands and description.

```
./devtool help
```

### execute a single command.

```
./devtool hello
```

If the command has arguments, then just follow them after the command like this:

```
./devtool hello msg="World"
```

You can find an example of the syntax for the command file in script/commands.json.

If you want to execute the command in a particular folder, then you can use:

```
./devtool --home=~/Dev list"
```

The output is in this form:

```
Exit code: 0
Wall time: 0.1 seconds
stdout:
total 128
drwxr-xr-x@ 15 paul  staff    480 15 Dec 23:31 .
drwxr-xr-x  93 paul  staff   2976 16 Dec 23:40 ..
drwxr-xr-x@ 16 paul  staff    512 17 Dec 00:10 .git
-rw-r--r--@  1 paul  staff    454 15 Dec 02:05 .gitignore
drwxr-xr-x  18 paul  staff    576 17 Dec 08:03 build
-rw-r--r--@  1 paul  staff   3239 15 Dec 01:24 CMakeLists.txt
-rw-r--r--@  1 paul  staff   1005 10 Dec 19:07 CMakePresets.json
drwxr-xr-x@  5 paul  staff    160 17 Dec 00:10 include
-rw-r--r--@  1 paul  staff  35149 13 Nov  2025 LICENSE
-rw-r--r--@  1 paul  staff   6837 15 Dec 23:31 README.md
-rwxr--r--@  1 paul  staff    137 14 Nov  2025 run.sh
drwxr-xr-x@  6 paul  staff    192 17 Dec 00:10 src
drwxr-xr-x@ 13 paul  staff    416 17 Dec 00:10 test
drwxr-xr-x@  3 paul  staff     96 15 Dec 01:59 Testing
-rw-r--r--@  1 paul  staff    174  5 Dec 01:18 vcpkg.json

stderr:
```

And if something fails:

```
Exit code: 127
Wall time: 0.1 seconds
stdout:


stderr:
/bin/bash: x: command not found

```

## depends on

### Dict

https://github.com/visualopsholdings/dict

### Dates

https://github.com/visualopsholdings/dates

## Is used with

https://github.com/visualopsholdings/devrunner

## Change Log

### 17-Dec-2026
- Changes to devrunner.
- Output in format that LM Studio uses for Qwen.
