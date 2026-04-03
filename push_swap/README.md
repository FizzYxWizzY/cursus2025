# Push Swap

*This project has been created as part of the 42 curriculum by miflury.*

## Description

Push Swap is a C program that sorts a stack of integers using a limited set of operations and two stacks (A and B). The goal is to sort stack A in ascending order with the fewest possible operations, implementing efficient sorting algorithms for various input sizes. This project focuses on algorithm design, data structures, and optimization in C programming.

The primary objectives are:
- Implement stack operations (push, swap, rotate, reverse rotate)
- Develop sorting algorithms for small stacks (2-5 elements) and larger ones using radix sort
- Minimize the number of operations for efficiency
- Handle input validation and error cases
- Work with a checker program to verify sorting correctness

This project enhances understanding of sorting algorithms, stack data structures, and performance optimization.

## Instructions

### Compilation

Compile the project using the provided Makefile:

```bash
make
```

This will generate the `push_swap` executable and build the libft library.

### Execution

Run the program with a list of integers as a single space-separated argument:

```bash
./push_swap "3 2 1 5 4"
```

The output will be a sequence of operations to sort the stack.

To verify the sorting, use the provided checker program:

```bash
./push_swap "3 2 1 5 4" | ./checker_linux "3 2 1 5 4"
```

Expected output: "OK" if sorted correctly, "KO" otherwise.

### Usage Example

```bash
arg="965214 345881 28689 425985 733686 773352 243906 735404 43054 445943 -32999 766635 90255 94235 -37046 873913 905385 283482 146988 814585 873265 -78127 979483 223615 -62515 87461 463196 589360 338860 -67881 675004 55662 108789 50513 -70286 262036 844473 945726 -79249 577303 -39800 107342 291932 521084 107710 886773 925983 626957 94105 538675 408668 436034 -83435 206873 523035 473834 257200 976690 482562 374277 937181 470581 697920 700837 34399 947323 75717 474136 859911 924025 294963 315663 212733 807073 -64046 699758 711497 380662 -69306 699637 47117 704402 247253 6561 702917 787335 97985 428402 163024 970618 776016 368151 755089 -87450 755993 811564 132963 614222 132276 684309";./push_swap $arg | ./checker_linux $arg; echo "In :";./push_swap $arg | wc -l
}
```

## Features

- ✅ Input validation for integers, duplicates, and overflow
- ✅ Stack operations: ra, pb, and other custom operations
- ✅ Sorting algorithms: optimized for 2, 3, 5 elements; radix sort for larger stacks
- ✅ Memory management with no leaks
- ✅ Error handling for invalid inputs
- ✅ Compatible with checker program for verification

## Technical Choices

- **Data Structure**: Circular linked lists for stacks to allow efficient rotations
- **Sorting Strategy**: Hybrid approach - hardcoded sorts for tiny stacks, radix sort for efficiency on large ones
- **Input Parsing**: Robust validation using custom functions from libft
- **Operations Output**: Printed to stdout for piping to checker
- **Normalization**: Numbers are normalized to indices for easier radix sorting

## Resources

### Documentation

- [Stack Data Structure](https://en.wikipedia.org/wiki/Stack_(abstract_data_type)) - Understanding stacks
- [Radix Sort Algorithm](https://en.wikipedia.org/wiki/Radix_sort) - Sorting algorithm used for larger stacks

### Articles and Tutorials

- [Sorting Algorithms Comparison](https://www.geeksforgeeks.org/sorting-algorithms/) - Overview of sorting methods
- [Linked Lists in C](https://www.learn-c.org/en/Linked_lists) - Implementing dynamic structures

### AI Usage

AI assistance was utilized for:
- **README.md Generation**: Structuring and writing the README.md file.

**Important Note**: No AI-generated code was incorporated into the implementation. All C code, algorithms, and logic were written manually following 42 School coding standards and norms.