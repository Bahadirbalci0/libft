*This project has been created as part of the 42 curriculum by bbalci.*

# libft

[![CI](https://github.com/Bahadirbalci0/libft/actions/workflows/ci.yml/badge.svg)](https://github.com/Bahadirbalci0/libft/actions/workflows/ci.yml)
![Language: C](https://img.shields.io/badge/language-C-A8B9CC?logo=c&logoColor=white)
![42 project](https://img.shields.io/badge/42-project-000000?logo=42&logoColor=white)

A C library of 43 functions written from scratch: reimplementations of common
`libc` functions, string utilities and a singly linked list. It is the first
project of the 42 curriculum and the base for later ones. Only `malloc`, `free`
and `write` are used from the system.

## Getting started

Requires `make` and a C compiler.

```bash
git clone https://github.com/Bahadirbalci0/libft.git
cd libft
make
```

```c
#include "libft.h"

int	main(void)
{
	char	**words;
	int		i;

	words = ft_split("split this sentence", ' ');
	if (!words)
		return (1);
	i = 0;
	while (words[i])
	{
		ft_putendl_fd(words[i], 1);
		free(words[i++]);
	}
	free(words);
	return (0);
}
```

```bash
cc main.c -L. -lft -o demo && ./demo
```

| Command | Action |
|---|---|
| `make` | Build `libft.a` |
| `make test` | Build and run the tests |
| `make clean` | Remove object files |
| `make fclean` | Remove object files, the library and the test program |
| `make re` | Rebuild from scratch |

## Functions

### From the C library

| Group | Functions |
|---|---|
| Characters | `ft_isalpha` `ft_isdigit` `ft_isalnum` `ft_isascii` `ft_isprint` `ft_toupper` `ft_tolower` |
| Memory | `ft_memset` `ft_bzero` `ft_memcpy` `ft_memmove` `ft_memchr` `ft_memcmp` `ft_calloc` |
| Strings | `ft_strlen` `ft_strlcpy` `ft_strlcat` `ft_strchr` `ft_strrchr` `ft_strncmp` `ft_strnstr` `ft_strdup` |
| Conversion | `ft_atoi` |

### Additional utilities

| Function | Description |
|---|---|
| `ft_substr` | Extract part of a string |
| `ft_strjoin` | Concatenate two strings into a new one |
| `ft_strtrim` | Remove a set of characters from both ends |
| `ft_split` | Split a string into an array of words |
| `ft_itoa` | Convert an integer to a string |
| `ft_strmapi` | Build a new string by applying a function to each character |
| `ft_striteri` | Apply a function to each character in place |
| `ft_putchar_fd` `ft_putstr_fd` `ft_putendl_fd` `ft_putnbr_fd` | Write to a file descriptor |

### Linked list

| Function | Description |
|---|---|
| `ft_lstnew` | Create a node |
| `ft_lstadd_front` `ft_lstadd_back` | Add a node at either end |
| `ft_lstsize` `ft_lstlast` | Count the nodes, or get the last one |
| `ft_lstdelone` `ft_lstclear` | Free one node, or the whole list |
| `ft_lstiter` `ft_lstmap` | Apply a function to each node, or build a new list from the results |

## Implementation notes

- `ft_memmove` copies backwards when the destination starts after the source, so
  overlapping regions are handled correctly.
- `ft_calloc` rejects sizes whose product would overflow.
- `ft_split` and `ft_lstmap` free everything already allocated if an allocation
  fails halfway.
- `ft_itoa` and `ft_putnbr_fd` work on a `long`, so `INT_MIN` is converted
  correctly.

## Testing

`make test` compares the `libc` functions with the originals and checks the others
against expected results, including edge cases such as `INT_MIN`, overlapping
memory and empty strings. The tests are built with AddressSanitizer and
UndefinedBehaviorSanitizer, and run on every push with GCC and Clang.

## Resources

- Linux manual pages (`man 3 string`, `man 3 malloc`, `man 2 write`)

### AI usage

During the project, AI was used as a tutor and reviewer: to explain concepts such
as pointer arithmetic and overflow protection, to analyse edge cases and to review
code against the 42 coding style. After the project was completed, this README,
the tests, the CI configuration and the corrections to `ft_strrchr`, `ft_atoi`
and `ft_putstr_fd` were made with AI assistance.

## Author

**Bahadır Balcı** ([@Bahadirbalci0](https://github.com/Bahadirbalci0), `bbalci` at 42 Istanbul)
