*This project has been created as part of the 42 curriculum by nsaravan.*

# get_next_line

## Description

`get_next_line` is a 42 project where the goal is to write a function that reads from a file descriptor and returns one line at a time.

The function prototype is:

```c
char	*get_next_line(int fd);
```

Each call to `get_next_line()` returns the next line from the given file descriptor. If the line contains a newline character, the returned string includes the terminating `\n`. If the end of the file is reached and the final line does not end with `\n`, the final line is returned without a newline. When there is nothing left to read, or if an error occurs, the function returns `NULL`.

This project is mainly about understanding file descriptors, the `read()` function, dynamic memory allocation, and static variables.

## Instructions

The mandatory files for this project are:

```text
get_next_line.c
get_next_line_utils.c
get_next_line.h
```

To compile with a selected buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o test
```

To compile without defining `BUFFER_SIZE` manually:

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o test
```

If `BUFFER_SIZE` is not defined during compilation, the header file defines a default value:

```c
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif
```

Example usage:

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

Example file content:

```text
Hello
World
42
```

Expected output:

```text
Hello
World
42
```

## Algorithm and Design Choices

This implementation uses a static variable called `bowl` to store data that has already been read but has not yet been returned as a line.

The main reason a static variable is needed is that `read()` does not always stop exactly at the end of a line. Depending on `BUFFER_SIZE`, it may read only part of a line, exactly one line, or more than one line at once. Any extra data after a newline must be saved for the next call to `get_next_line()`.

The algorithm is divided into four main steps:

1. Read from the file descriptor into a temporary buffer called `bucket`.
2. Join the content of `bucket` into the saved string `bowl`.
3. Extract one complete line from `bowl`.
4. Save the remaining characters after the extracted line for the next call.

This allows repeated calls to `get_next_line()` to return a file line by line.

## Function Breakdown

### `get_next_line`

`get_next_line()` is the main function.

It checks whether the file descriptor is valid and whether `BUFFER_SIZE` is greater than zero. It then calls `read_file()` to fill the static `bowl` until a newline is found or until the end of the file is reached.

After reading, it calls `extract_line()` to create the line that will be returned. Then it calls `save_leftovers()` to keep the remaining data in `bowl` for the next call.

### `read_file`

`read_file()` allocates a temporary buffer called `bucket` with this size:

```c
BUFFER_SIZE + 1
```

The extra byte is used for the null terminator `\0`, so the buffer can be treated as a C string after reading.

This function keeps reading while there is no newline inside `bowl` and while `read()` continues to return bytes.

### `read_tukar`

`read_tukar()` performs the actual `read()` call:

```c
read(fd, bucket, BUFFER_SIZE)
```

This follows the subject requirement because the amount passed to `read()` is exactly `BUFFER_SIZE`.

After reading, the buffer is null-terminated. Then the new content is joined with the existing `bowl` using `ft_strjoin()`.

If `read()` returns `-1`, the function frees allocated memory and returns `NULL`.

### `extract_line`

`extract_line()` creates the string that will be returned by `get_next_line()`.

It counts characters from the beginning of `bowl` until it reaches either a newline or the end of the string. If a newline exists, it includes the newline in the returned line.

Example:

```text
bowl = "Hello\nWorld"
```

The extracted line is:

```text
"Hello\n"
```

### `save_leftovers`

`save_leftovers()` saves everything after the first newline.

Example:

```text
bowl = "Hello\nWorld"
```

After returning:

```text
"Hello\n"
```

The leftover saved for the next call is:

```text
"World"
```

If there is no newline left in `bowl`, the old memory is freed and the function returns `NULL`.

## Helper Functions

Since libft is not allowed in this project, the required helper functions are recreated in `get_next_line_utils.c`.

| Function | Purpose |
|---------|---------|
| `ft_strlen` | Counts the length of a string |
| `has_fish` | Checks whether a string contains a newline character |
| `ft_strdup` | Duplicates a string using allocated memory |
| `ft_strjoin` | Joins two strings into a newly allocated string |

The function `has_fish()` is used to decide whether reading should stop. If `bowl` already contains a newline, the function can stop reading and return the current line.

## Static Variable Explanation

A normal local variable disappears when a function returns. A static variable keeps its value between function calls.

This project uses:

```c
static char	*bowl;
```

The static `bowl` remembers data that was read but not yet returned.

Example:

```text
File content: Hello\nWorld\n
```

If `read()` reads this data into memory, `get_next_line()` should only return:

```text
Hello\n
```

The remaining data:

```text
World\n
```

must be kept for the next call. This is the role of the static variable.

## Buffer Size

`BUFFER_SIZE` controls how many bytes are read each time `read()` is called.

Examples:

```bash
-D BUFFER_SIZE=1
-D BUFFER_SIZE=42
-D BUFFER_SIZE=1024
```

A small buffer size reads very little at a time. A larger buffer size may read more than one line at once. The static `bowl` allows the function to handle both cases by saving leftovers between calls.

## Error Handling

The function returns `NULL` when:

- the file descriptor is invalid
- `BUFFER_SIZE` is less than or equal to zero
- `read()` returns `-1`
- memory allocation fails
- there is nothing left to read

Allocated memory is freed when it is no longer needed to reduce the risk of memory leaks.

## Resources

The following resources were used to understand and test this project:

- 42 get_next_line subject
- C manual page for `read`
- C manual page for `malloc`
- C manual page for `free`
- C manual page for `open`
- C manual page for file descriptors
- Peer discussion and review
- Manual testing with different files and buffer sizes
- External testers for additional verification
- Valgrind for memory leak checking

## AI Usage

AI was used as a learning assistant to better understand and review the project, especially:

- file descriptors
- the `read()` function
- `BUFFER_SIZE`
- static variables
- leftover management using `bowl`
- memory allocation and freeing
- explaining the algorithm
- debugging compiler and tester output
- preparing tests and README documentation

AI was used for explanation, review, and debugging guidance. The implementation was still tested manually and with external testers to verify its behavior.

## Testing

The project was tested with different types of files and input patterns, including:

- empty files
- files with one line
- files with multiple lines
- files containing only newlines
- files without a final newline
- standard input
- different `BUFFER_SIZE` values

The project was also checked with Norminette and memory-checking tools.

## Notes

This implementation is for the mandatory part only.

The bonus part, which requires managing multiple file descriptors at the same time using `_bonus.c` and `_bonus.h` files, was not implemented because it is outside the mandatory requirements.

