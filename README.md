*This project has been created as part of the 42 curriculum by ammomen.*

# ft_printf

## Description

`ft_printf` implements the mandatory 42 subset of C’s `printf`. It writes formatted output to standard output and returns the number of bytes written, or `-1` on error. The project builds a static library, `libftprintf.a`, with no dependency on Libft.

```c
#include "ft_printf.h"

int ft_printf(const char *format, ...);
```

### Supported conversions

| Conversion | Argument read by `va_arg` | Output |
| --- | --- | --- |
| `%c` | `int` | One byte, including `'\0'` |
| `%s` | `char *` | A string up to, but excluding, its terminating NUL |
| `%p` | `void *` | A lowercase hexadecimal address prefixed with `0x`, or `(nil)` |
| `%d`, `%i` | `int` | Signed decimal |
| `%u` | `unsigned int` | Unsigned decimal |
| `%x`, `%X` | `unsigned int` | Hexadecimal with lowercase or uppercase letters |
| `%%` | None | A literal `%` |

Flags, field width, precision and length modifiers are outside the mandatory scope.

## Instructions

### Build

Run `make` in the project directory. You’ll need a C compiler (`cc`), `make` and `ar`. The Makefile compiles with `-Wall -Wextra -Werror` and creates `libftprintf.a` in the same directory.

| Command | Effect |
| --- | --- |
| `make` or `make all` | Build the library if needed |
| `make clean` | Remove object files |
| `make fclean` | Remove object files and the library |
| `make re` | Rebuild from scratch |

### Compile and run an example

Save this as `demo.c` beside the Makefile. The example prints the same value in decimal and hexadecimal, then checks the return value.

```c
#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Progress: %u%% (0x%X)\n", 42u, 42u);
    return (count != 21);
}
```

Link the archive after the source file.

```sh
cc -Wall -Wextra -Werror demo.c libftprintf.a -o demo
./demo
echo $?
```

Expected output:

```text
Progress: 42% (0x2A)
0
```

The first line contains 20 visible bytes plus a newline. The second line is the program’s exit status. A zero means `ft_printf` returned the expected count of 21.

### Optional tests

If you have the separate `checks` directory alongside the project directory, run `python3 ../checks/run.py` on Linux with glibc. The runner works on a temporary copy and runs Norminette if installed. Add `--sanitize=undefined` for UndefinedBehaviorSanitizer or `--sanitize` for both AddressSanitizer and UndefinedBehaviorSanitizer.

## Behavior and limits

The target platform is x86-64 Linux with glibc.

- **Null pointers.** This implementation prints `(null)` for a null `%s` argument as a defensive extension. For `%p`, pass a `void *` such as `(void *)&object` or `(void *)0`. A bare `0` passed through `...` has type `int`.
- **Invalid formats.** A null format pointer, a trailing `%` or an unsupported conversion returns `-1`.
- **Output errors.** A failed write or a byte count that would exceed `INT_MAX` returns `-1`. Bytes already written remain in the output.
- **Caller responsibility.** Missing arguments or incompatible types can cause undefined behavior. The format string tells the function what to read, but provides no way to verify what the caller supplied.

## Algorithm and data structures

### Parsing and argument handling

`ft_printf` scans the format string once. It writes ordinary bytes directly. When it encounters `%`, it passes the next character and the address of its `va_list` to `print_argument`. This lets each conversion advance the same argument list.

In the example above, `%u` consumes the first `42u`, `%%` writes a percent sign without consuming an argument, and `%X` consumes the second `42u`. For `%c`, the helper reads an `int` because C promotes a `char` passed through `...` to `int` on this platform. `fp_char` then converts the value to one unsigned byte.

### Number conversion

`fp_number` uses a single `uintmax_t` value for decimal and hexadecimal output. For signed input, `print_signed` widens the value to `long long` before negating it so that even `INT_MIN` has a representable magnitude. For `%p`, `print_pointer` converts the address to `uintptr_t` before passing it to the same digit printer.

The printer finds the largest power of the base that fits the value, then emits digits from left to right. For decimal `507`, the middle step preserves the zero.

| Place | Value before division | Digit printed | Remainder |
| ---: | ---: | ---: | ---: |
| 100 | 507 | 5 | 7 |
| 10 | 7 | 0 | 7 |
| 1 | 7 | 7 | 0 |

Starting at place `1` ensures that zero prints as `0`. The loop checks `value / place >= base` before multiplying `place` by `base`, which prevents overflow.

### Output and complexity

Only `fp_char` calls `write`. It increments a shared count after each successful byte and sets it to `-1` on failure. This makes embedded NUL bytes easy to count, at the cost of one system call per output byte.

For a format of **F** bytes and **B** output bytes, the algorithm takes **O(F + B)** time and **O(1)** extra space on the target platform. It uses no heap allocation, recursion or output buffer.

## Resources

- *42 ft_printf subject, version 12.1* — mandatory conversions and build requirements.
- [printf(3)](https://man7.org/linux/man-pages/man3/printf.3.html) — format syntax and return values.
- [stdarg(3)](https://man7.org/linux/man-pages/man3/stdarg.3.html) — variadic argument handling.
- [write(2)](https://man7.org/linux/man-pages/man2/write.2.html) — byte counts and write errors.
- [GNU C Library output conversions](https://sourceware.org/glibc/manual/2.41/html_node/Other-Output-Conversions.html) — glibc’s handling of null strings and pointers.
- [GNU ar](https://sourceware.org/binutils/docs/binutils/ar.html) — creating static archives.

### AI use

I used AI to help interpret the project subject, review my C code and Makefile, write comments and documentation, and create and run tests comparing `ft_printf` with `printf` and checking error handling.
