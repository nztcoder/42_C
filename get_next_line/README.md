*This project has been created as part of the 42 curriculum by oznachki.*
# get_next_line
## Description
**get_next_line** is a core project at **42 School**.

This project focuses on mastering:
- Static variables
- File descriptors
- Dynamic memory allocation
- Buffer-based reading
- Memory leak prevention
The function must be able to handle varying buffer sizes and ensure no memory leaks occur during execution.

## Function Prototype
```c
char *get_next_line(int fd);
```
---
## Compilation
Since `get_next_line` is not a standalone program, it must be compiled together with a `main.c` file and the utility functions. You must define `BUFFER_SIZE` at compile time or rely on the default value.

---

## Instructions
### 1. Read & Accumulate (`read_from_file`)
- Data is read from the file descriptor into a temporary buffer of size `BUFFER_SIZE`.
- Since the line length is unknown, reading is done in chunks.
- Each chunk is appended to a static buffer called the **stash**.
- Reading continues until a newline (`\n`) is found or EOF is reached.
**Why static?**
A static variable preserves its value between function calls, allowing leftover data to be reused.
---
### 2. Extract Line (`extract_line`)
- The stash is scanned for the first newline character.
- Memory is allocated for the substring from index `0` to `\n` (inclusive).
- This substring is returned to the caller.
---
### 3. Clean Stash (`trim_line`)
- After extracting the line, remaining characters must be preserved.
- A new string is allocated for the leftover data.
- The old stash is freed and replaced.
- If no data remains, the stash is freed and set to `NULL`.
This ensures no data is lost between calls.
---
## Bonus: Multiple File Descriptors
For the bonus part, the single static stash is replaced with an array indexed by file descriptor:
```c
static char *stash[OPEN_MAX];
```
This allows simultaneous reading from multiple file descriptors without data conflicts.

---

## Algorithm Explanation & Justification

The logic of `get_next_line` is built around the concept of **persistence** using a `static` variable. Unlike standard local variables, which are destroyed after a function returns, a static variable retains its value between function calls. This is essential for this project because reading a file in fixed chunks (`BUFFER_SIZE`) rarely aligns perfectly with line breaks.

The algorithm can be broken down into three distinct phases:

### Phase 1: Read and Accumulate
**The Goal:** Read data from the file descriptor until a newline character (`\n`) is found or the End of File (EOF) is reached.

* **Implementation:** The function enters a loop where it reads `BUFFER_SIZE` bytes into a temporary buffer. This buffer is immediately joined with the `static stash` (the cumulative string) using `ft_strjoin`.
* **Justification:** System calls like `read()` are expensive. Reading byte-by-byte is inefficient, while reading the entire file at once consumes too much memory. Reading in chunks (buffers) strikes a balance between performance and memory usage.

### Phase 2: Extract the Line
**The Goal:** Isolate the line to be returned to the user (including the `\n`).

* **Implementation:** Once a newline is detected in the `stash`, the function calculates the length up to that character. Memory is allocated (`malloc`) for the exact size of the line, and the data is copied from the `stash`.
* **Justification:** The project specification requires returning a single line. Since we don't know the line length in advance, dynamic allocation is strictly necessary.

### Phase 3: Clean and Update Stash (Trimming)
**The Goal:** Prepare the `static stash` for the next function call.

* **Implementation:** After extracting the line, the `stash` usually contains "leftover" characters (the beginning of the next line). The algorithm allocates a new string for this suffix, copies it, frees the old `stash`, and points the static variable to the new address.
* **Justification:** This step prevents **data loss** (we save the start of the next line) and **memory leaks** (we free the processed data). If the `stash` becomes empty (end of file), it is freed completely and set to `NULL` to reset the state.

### Complexity Analysis
* **Time Complexity:** The function is roughly linear `O(n)` relative to the line length, as it iterates through the string to find the newline and copy data.
* **Memory Management:** Strict management is applied. Every `malloc` is paired with a `free` (either immediately after use or during the trim phase) to ensure the program is leak-free, verified by Valgrind.
