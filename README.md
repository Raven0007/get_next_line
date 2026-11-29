*This project has been created as part of the 42 curriculum by ablaila.*
 
# get_next_line
 
## Description
 
**get_next_line** is a C function that returns **one line per call** from a file descriptor.
 
```c
char *get_next_line(int fd);
```
 
- A line ends with `\n` (included in the result) or with EOF.
- Returns `NULL` at the end of the file or on error.
- The returned line is allocated: the caller must `free` it.
- The read size is set at compile time with `BUFFER_SIZE`.
**Bonus:** reads from several file descriptors at the same time without losing the position of any of them.
 
## Instructions
 
```bash
# Mandatory
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
 
# Bonus
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c -o gnl_bonus
```
 
Usage example:
 
```c
int   fd = open("test.txt", O_RDONLY);
char  *line;
 
while ((line = get_next_line(fd)) != NULL)
{
    printf("%s", line);
    free(line);
}
close(fd);
```
 
## Algorithm and data structure
 
**Data structure:** a **static linked list of chunks**. Each node holds one piece of text read from the file. The list keeps the data already read but not yet returned.
 
```c
typedef struct s_list
{
    char            *content;
    struct s_list   *next;
}   t_list;
```
 
**Algorithm**, on each call:
 
1. Read `BUFFER_SIZE` bytes and add them as a new node, until the last node contains a `\n` or EOF is reached.
2. Allocate the line once and copy the nodes into it, up to the first `\n`.
3. Keep the text after the `\n` as a single leftover node, free the rest of the list.
4. Return the line.

**Why a linked list?**
 
- Chunks are stored once and never recopied, unlike repeated `strjoin` which copies everything at each read.
- The line is built with one allocation of the right size.
- Only the last node is searched for `\n`, so no text is scanned twice.

**Bonus:** the static variable becomes an array of lists, one per fd (`static t_list *list[1024]`), so each file keeps its own leftover.
 
## Resources
 
- `man 3 read`, `man 3 open`
- [The Unix Filesystem — Low-Level ](https://www.usna.edu/Users/cs/wcbrown/courses/IC221/classes/L09/Class.html)
- [cppreference — Storage duration (static variables)](https://en.cppreference.com/w/c/language/storage_duration)
- [Valgrind User Manual](https://valgrind.org/docs/manual/manual.html)
**Use of AI:** Claude was used to find resources about the concepts studied (file descriptors, `read`, static variables, linked lists).
- Debug and merge between Valgrind and Gdb (Identifying bugs in each fonction call).

- The code was written and tested by me.
 