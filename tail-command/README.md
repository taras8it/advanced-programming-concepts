# Report "Linux utility: tail command"

### Author: Oleksandr Kuprii

### Date: 27-01-2023

### Email: [510190@student.saxion.nl](mailto:510190@student.saxion.nl)

---

## Table of contents

1. Introduction
2. Description of `tail` utility?
3. Syntax and supported flags
4. Implementation
5. Project structure
6. Conclusion
7. References

## 1. Introduction

Programmers use command line a lot for various reasons - to run development
tools, to write scripts in a terminal and many more. There are many existing
command line utilities these days. During this project `tail`
utility was implemented in C++.

## 2. Description of `tail` utility?

`tail` displays the last part of the file. By default, it prints 10 last lines
of the file. But it supports a few flags to control its behaviour.

## 3. Syntax and supported flags

It has the following syntax:

```shell
tail [OPTION]... [FILE]...
```

Worth noting, that the command also accepts multiple files. The output in this
case looks like this:

```
$ tail file1 file2

==> file1 <==
<content of file1>

==> file2 <==
<content of file2>
```

**Most common flags:**

* -n \<`number`\> - displays `number` of lines from the end of the file
    ```shell
    tail -n <number_of_lines> [FILE]...
    ```
* -c \<`number`\> - displays `number` of bytes from the end of the file
    ```shell
    tail -n <number_of_bytes> [FILE]...
    ```
* -q - suppresses printing of headers when multiple files are being examined.
* -f - causes tail to not stop when end of file is reached, but rather to
  wait for additional data to be appended to the input.

> Note: `-n` and `-c` flags cannot be used in the same time.

It also has more flags, but they are not covered in this report.  
On some systems the implementation of `tail` command differs, so refer to the
documentation of the utility you are using.

## 4. Implementation

For the custom tail command all before mentioned flags were implemented
(-n, -c, -q, -f).
Additionally, `-v` option was implemented. This flag is missing in the
implementation of the command on the author's machine. It may exist on
other systems.

The purpose of this option is to print the file headers:

```
$ tail -v file1
==> file1 <==
<content of file1>
```

> Note: `q` and `v` flags cannot be used in the same time.

All flags are working in the same way as in the standard utility.

Nevertheless, it also supports piping. However, only two flags are supported -
`-n` and `-c`. Others do not have any effect.

Example of usage:

```
$ cat <file> | tail
<10 last lines of the file>
```

```
$ cat <file> | tail -n 4
<4 last lines of the file>
```

```
$ cat <file> | tail -c 30
<30 last bytes of the file>
```

## 5. Project structure

The project has the following structure:

```text
tail-command
│   .gitignore
│   CMakeLists.txt
│   main.cpp   
│   
└───src
│   │   file_watcher.cpp
│   │   file_watcher.h
│   │   program.cpp
│   │   program.h
```

`.gitignore` - specify untracked files that Git should ignore  
`CMakeLists.txt` - a set of instructions describing project for CMake tool  
`main.cpp` - a main entry to execute the project

`src/` - a directory with source files
`src/program.h` - declaration of the program
`src/program.cpp` - implementation of the program  
`src/file_watcher.h` - declaration of the class used to watch file changes
`src/file_watcher.cpp` - implementation of the file_watcher class

CMake was used to build this project.

## 6. Conclusion

During this project `tail` command line utility was implemented in C++. It
replicates the behaviour of the original command but is missing some flags. The
project introduced `-v` flag. The utility supports watching for file changes
with `-f` option and piping.

## 7. References

1. https://www.linuxfoundation.org/blog/blog/classic-sysadmin-14-tail-and-head-commands-in-linux-unix#:~:text=Linux%20Tail%20Command%20Syntax&text=Tail%20is%20a%20command%20which,of%20a%20file%2C%20then%20exits.&text=as%20you%20can%20see%2C%20this,%2Fvar%2Flog%2Fmessages
