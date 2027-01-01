# Cmtexe (Comment Exec)

Reads through a file line by line. Upon encountering a line with the provided comment prefix, it will execute a given command, passing in the rest of the comment line.

This can be useful for code generation, as well as other small tasks. As the consumer provides the comment prefix, it is an entirely language agnostic tool.

The library is provided as either a STB style header or a standalone executable.

As an example, given this file, main.c:
```c
//-c-cmt I\'m good, thank you.
int main(){
    //-c-cmt I\'m not good, bye.
    return 0;
}
```
Running:
```bash
cmtexe main.c //-c-cmt "echo Hello, How do you do?"
```
Will output:
```
Hello, how do you do? Hello, I'm good, thank you.
Hello, how do you do? Hello, I'm not good, bye.
```