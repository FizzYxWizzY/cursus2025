# Get Next Line

_This project has been created as part of the 42 curriculum by miflury._

## Description

Get Next Line (GNL) is a C function that reads a file descriptor line by line, returning one line at a time on each function call. This project is designed to teach efficient file reading techniques, static variables usage, and proper memory management in C programming.

The primary goal is to implement a function that:
- Reads from any file descriptor one line at a time
- Returns each line including the newline character (when present)
- Returns NULL when reaching end of file or encountering an error
- Maintains state between function calls using static variables
- Works efficiently with a configurable buffer size
- Handles multiple file descriptors correctly

This project serves as a fundamental building block for understanding file I/O operations and is essential for more advanced projects in the 42 curriculum.

## Instructions

### Compilation

Since there's no Makefile provided, compile manually using gcc:

```bash
# Basic compilation with default buffer size (4)
gcc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c

# Compilation with custom buffer size
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=1024 get_next_line.c get_next_line_utils.c

# For testing (uncomment the main function first)
gcc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c -o gnl_test
```

### Execution

```bash
# Run with the provided test files
./a.out

# Test with different files
echo "Hello\nWorld\n" > test_file.txt
# Then modify the main function to use the file instead of stdin
```

### Usage Example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    char *line;
    
    if (fd == -1)
        return (1);
        
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("Line: %s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Testing

The project includes several test files:
- `test.txt` - Standard text file for testing
- `test2.txt` - Additional test cases
- `empty.txt` - Empty file edge case
- Compiled executable `a.out` for quick testing

## Algorithm Explanation and Justification

### Core Algorithm Design

The implementation uses a **static buffering strategy** with persistent state management:

```c
typedef struct s_file
{
    int     fd;           // Current file descriptor being read
    int     pos;          // Current position within the buffer
    int     read_size;    // Number of bytes read in current buffer
    char    buffer[BUFFER_SIZE];  // Internal buffer for read operations
} t_file;
```

### Algorithm Flow

1. **Initialization Phase** (`init_fd`):
   - Checks if the current file descriptor matches the stored one
   - Resets buffer state when switching between different file descriptors
   - Ensures proper state management for multiple FD usage

2. **Line Reading Phase** (`read_line`):
   - Manages buffer refilling when exhausted
   - Processes characters one by one until newline or EOF
   - Dynamically builds the output line using `ft_strjoinc`

3. **Memory Management**:
   - Uses `ft_strjoinc` to append characters while reallocating memory efficiently
   - Frees previous string allocations automatically
   - Returns NULL on allocation failures

### Algorithm Justification

**Why This Approach?**

1. **Memory Efficiency**: 
   - Reads file in configurable chunks (BUFFER_SIZE) rather than loading entire file
   - Dynamically allocates only necessary memory for each line
   - Prevents excessive memory usage on large files

2. **Performance Optimization**:
   - Minimizes system calls by buffering reads
   - Buffer size is configurable (1 to 10,000,000 bytes) for different use cases
   - Static variables maintain state without function parameters

3. **Robustness**:
   - Handles multiple file descriptors correctly
   - Manages edge cases: empty files, files without trailing newlines
   - Proper error handling for failed reads and allocations

4. **Simplicity**:
   - Clean separation between buffer management and line construction
   - Straightforward character-by-character processing
   - Minimal external dependencies

**Key Design Decisions**:

- **Static Structure**: Eliminates need for global variables while maintaining state
- **Character-by-Character Building**: Ensures precise line boundaries and handles any line length
- **Buffer Size Limits**: Prevents excessive memory allocation (max 10MB buffer)
- **Immediate Memory Cleanup**: Old strings freed automatically in `ft_strjoinc`

This algorithm balances memory efficiency, performance, and code maintainability while correctly handling all edge cases specified in the 42 project requirements.

## Features

- ✅ Line-by-line file reading from any file descriptor
- ✅ Configurable buffer size (1 to 10,000,000 bytes)
- ✅ Multiple file descriptor support with proper state management
- ✅ Memory leak prevention with automatic cleanup
- ✅ Error handling for invalid file descriptors and read failures
- ✅ Works with files, standard input, and pipes
- ✅ Handles edge cases (empty files, no trailing newline)

## Technical Choices

- **Static Variables**: Used for maintaining state between function calls without global variables
- **Dynamic Memory Allocation**: Lines built character-by-character with precise memory allocation
- **Struct-based State**: Organized approach to managing file descriptor state
- **Error Handling**: Comprehensive error checking for system calls and memory allocation

## Resources

### Documentation
- [read(2) - Linux manual page](https://man7.org/linux/man-pages/man2/read.2.html) - System call documentation
- [File Descriptors](https://www.gnu.org/software/libc/manual/html_node/Low_002dLevel-I_002fO.html) - GNU C Library documentation
- [Static Variables in C](https://www.geeksforgeeks.org/static-variables-in-c/) - Understanding static storage

### Articles and Tutorials
- [Understanding Buffer Sizes](https://stackoverflow.com/questions/236861/how-do-you-determine-the-ideal-buffer-size) - Buffer optimization strategies
- [Memory Management in C](https://www.learn-c.org/en/Dynamic_memory_allocation) - Dynamic allocation best practices
- [File I/O in C](https://www.tutorialspoint.com/cprogramming/c_file_io.htm) - File operations tutorial

### AI Usage
AI assistance was utilized for:
- **Documentation Generation**: Creating comprehensive README structure and formatting

**Important Note**: No AI-generated code was directly incorporated into the implementation. All C code, algorithm design, and core logic were written manually following 42 School coding standards and norms.