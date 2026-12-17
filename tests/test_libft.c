/*
** Unit tests for libft. Functions that exist in the C library are compared
** with the original; the others are checked against their expected result.
*/

#include "../libft.h"
#include <ctype.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int	g_total;
static int	g_failed;

#define CHECK(cond) do { \
	g_total++; \
	if (!(cond)) \
	{ \
		g_failed++; \
		printf("FAIL %s:%d: %s\n", __func__, __LINE__, #cond); \
	} \
} while (0)

static int	sign(int n)
{
	return ((n > 0) - (n < 0));
}

static int	equals_and_free(char *actual, const char *expected)
{
	int	same;

	same = actual && strcmp(actual, expected) == 0;
	free(actual);
	return (same);
}

static void	test_characters(void)
{
	for (int c = -1; c < 256; c++)
	{
		if (c < 128)
		{
			CHECK(!ft_isalpha(c) == !isalpha(c));
			CHECK(!ft_isdigit(c) == !isdigit(c));
			CHECK(!ft_isalnum(c) == !isalnum(c));
			CHECK(!ft_isprint(c) == !isprint(c));
			CHECK(ft_toupper(c) == toupper(c));
			CHECK(ft_tolower(c) == tolower(c));
		}
		CHECK(!ft_isascii(c) == !(c >= 0 && c <= 127));
	}
}

static void	test_memory(void)
{
	char	a[32];
	char	b[32];
	char	*zeroed;

	memset(a, 'x', 32);
	memset(b, 'x', 32);
	CHECK(ft_memset(a, 300, 10) == a);
	memset(b, 300, 10);
	CHECK(memcmp(a, b, 32) == 0);
	ft_bzero(a, 5);
	memset(b, 0, 5);
	CHECK(memcmp(a, b, 32) == 0);
	CHECK(ft_memcpy(a, "hello", 6) == a && strcmp(a, "hello") == 0);
	strcpy(a, "0123456789");
	strcpy(b, "0123456789");
	CHECK(ft_memmove(a + 2, a, 6) == a + 2);
	memmove(b + 2, b, 6);
	CHECK(strcmp(a, b) == 0);
	ft_memmove(a, a + 3, 6);
	memmove(b, b + 3, 6);
	CHECK(strcmp(a, b) == 0);
	CHECK(ft_memchr("ab\0cd", 'c', 5) != NULL);
	CHECK(ft_memchr("abcd", 'd', 3) == NULL);
	CHECK(ft_memcmp("abc", "abc", 3) == 0);
	CHECK(ft_memcmp("a\xff", "a\x01", 2) > 0);
	CHECK(ft_memcmp("abc", "xyz", 0) == 0);
	zeroed = ft_calloc(8, 4);
	CHECK(zeroed != NULL);
	for (int i = 0; zeroed && i < 32; i++)
		CHECK(zeroed[i] == 0);
	free(zeroed);
	CHECK(ft_calloc(SIZE_MAX, 2) == NULL);
}

static void	test_search(void)
{
	const char	*s = "abcabc";

	for (int c = 0; c < 128; c++)
	{
		CHECK(ft_strchr(s, c) == strchr(s, c));
		CHECK(ft_strrchr(s, c) == strrchr(s, c));
		CHECK(ft_strrchr("", c) == NULL || c == 0);
	}
	CHECK(ft_strrchr("xbc", 'x') != NULL);
	CHECK(ft_strchr(s, 'b' + 256) == strchr(s, 'b' + 256));
	CHECK(ft_strrchr(s, 'b' + 256) == strrchr(s, 'b' + 256));
	CHECK(ft_strnstr(s, "ca", 6) == s + 2);
	CHECK(ft_strnstr(s, "ca", 3) == NULL);
	CHECK(ft_strnstr(s, "", 0) == s);
	CHECK(ft_strnstr(s, "abcabcd", 10) == NULL);
	CHECK(ft_strncmp("abc", "abd", 2) == 0);
	CHECK(sign(ft_strncmp("abc", "abd", 3)) == -1);
	CHECK(sign(ft_strncmp("ab\xff", "ab\x01", 3)) == 1);
	CHECK(sign(ft_strncmp("ab", "abc", 5)) == -1);
}

static void	test_strings(void)
{
	char	buf[8];

	CHECK(ft_strlen("") == 0 && ft_strlen("hello") == 5);
	CHECK(ft_strlcpy(buf, "hello world", 8) == 11
		&& strcmp(buf, "hello w") == 0);
	CHECK(ft_strlcpy(buf, "abc", 0) == 3 && strcmp(buf, "hello w") == 0);
	strcpy(buf, "abc");
	CHECK(ft_strlcat(buf, "defghij", 8) == 10 && strcmp(buf, "abcdefg") == 0);
	CHECK(ft_strlcat(buf, "xyz", 3) == 6);
	CHECK(equals_and_free(ft_strdup(""), ""));
	CHECK(equals_and_free(ft_strdup("hello"), "hello"));
	CHECK(equals_and_free(ft_substr("hello", 1, 3), "ell"));
	CHECK(equals_and_free(ft_substr("hello", 3, 99), "lo"));
	CHECK(equals_and_free(ft_substr("hello", 99, 2), ""));
	CHECK(equals_and_free(ft_strjoin("foo", "bar"), "foobar"));
	CHECK(equals_and_free(ft_strjoin("", ""), ""));
	CHECK(equals_and_free(ft_strtrim("  a b  ", " "), "a b"));
	CHECK(equals_and_free(ft_strtrim("xxxx", "x"), ""));
}

static void	test_numbers(void)
{
	const char	*values[] = {"0", "42", "-42", "+7", "  \t\n12abc", "--5",
		"", "2147483647", "-2147483648"};

	for (size_t i = 0; i < sizeof(values) / sizeof(*values); i++)
		CHECK(ft_atoi(values[i]) == atoi(values[i]));
	CHECK(equals_and_free(ft_itoa(0), "0"));
	CHECK(equals_and_free(ft_itoa(-907), "-907"));
	CHECK(equals_and_free(ft_itoa(INT_MAX), "2147483647"));
	CHECK(equals_and_free(ft_itoa(INT_MIN), "-2147483648"));
}

static void	check_split(const char *s, char c, const char **expected)
{
	char	**words;
	int		i;

	words = ft_split(s, c);
	CHECK(words != NULL);
	i = 0;
	while (words && words[i] && expected[i])
	{
		CHECK(strcmp(words[i], expected[i]) == 0);
		free(words[i++]);
	}
	CHECK(words && !words[i] && !expected[i]);
	free(words);
}

static char	upper_even(unsigned int i, char c)
{
	return (i % 2 == 0 ? (char)toupper(c) : c);
}

static void	upper_even_in_place(unsigned int i, char *c)
{
	*c = upper_even(i, *c);
}

static void	test_transform(void)
{
	char	s[] = "abcd";

	check_split("  split  this ", ' ', (const char *[]){"split", "this", NULL});
	check_split("one", ',', (const char *[]){"one", NULL});
	check_split(",,,", ',', (const char *[]){NULL});
	check_split("", ',', (const char *[]){NULL});
	CHECK(equals_and_free(ft_strmapi("abcd", upper_even), "AbCd"));
	ft_striteri(s, upper_even_in_place);
	CHECK(strcmp(s, "AbCd") == 0);
}

static void	test_output(void)
{
	char	buf[64];
	int		fds[2];
	ssize_t	len;

	if (pipe(fds) == -1)
		exit(2);
	ft_putchar_fd('a', fds[1]);
	ft_putstr_fd("bc", fds[1]);
	ft_putendl_fd("d", fds[1]);
	ft_putnbr_fd(INT_MIN, fds[1]);
	ft_putnbr_fd(0, fds[1]);
	ft_putnbr_fd(INT_MAX, fds[1]);
	close(fds[1]);
	len = read(fds[0], buf, sizeof(buf) - 1);
	close(fds[0]);
	buf[len < 0 ? 0 : len] = '\0';
	CHECK(strcmp(buf, "abcd\n-214748364802147483647") == 0);
}

static void	*duplicate(void *content)
{
	return (ft_strjoin(content, "!"));
}

static void	mark(void *content)
{
	*(char *)content = '*';
}

static void	test_lists(void)
{
	t_list	*list;
	t_list	*mapped;

	list = NULL;
	CHECK(ft_lstsize(list) == 0 && ft_lstlast(list) == NULL);
	ft_lstadd_back(&list, ft_lstnew(ft_strdup("two")));
	ft_lstadd_back(&list, ft_lstnew(ft_strdup("three")));
	ft_lstadd_front(&list, ft_lstnew(ft_strdup("one")));
	CHECK(ft_lstsize(list) == 3);
	CHECK(strcmp(list->content, "one") == 0);
	CHECK(strcmp(ft_lstlast(list)->content, "three") == 0);
	mapped = ft_lstmap(list, duplicate, free);
	CHECK(ft_lstsize(mapped) == 3);
	CHECK(mapped && strcmp(mapped->next->content, "two!") == 0);
	ft_lstiter(list, mark);
	CHECK(strcmp(list->content, "*ne") == 0);
	ft_lstclear(&list, free);
	ft_lstclear(&mapped, free);
	CHECK(list == NULL && mapped == NULL);
}

int	main(void)
{
	test_characters();
	test_memory();
	test_search();
	test_strings();
	test_numbers();
	test_transform();
	test_output();
	test_lists();
	printf("%d/%d checks passed\n", g_total - g_failed, g_total);
	return (g_failed != 0);
}
