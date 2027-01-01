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

Providing "-" instead of a file will result in stdin being the input. Providing "-" instead of a command will result in each comment's args to stdout. As a concequence and as an example of how this can be useful, you can use cmtexe as a crude todo system:

```c
int main(){
    //TODO Why is this returning an err code?
    return 1;
}
//TODO Write the program 
```
```bash
cmtexe main.c //TODO - | sed 's/^/-[] /' > todos.txt
```
Will produce the following todos file:
```
-[]  Why is this returning an err code?
-[]  Write the program 
```