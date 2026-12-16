/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:33:06 by kgan              #+#    #+#             */
/*   Updated: 2026/12/05 15:33:06 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// returns the length of string s (0 if s is NULL)
size_t	ft_strlen(const char *s)
{
	// counter for the number of characters before '\0'
	size_t	i;

	// guard against NULL so we don't segfault
	if (!s)
		return (0);
	i = 0;
	while (s[i])
		i++;
	return (i);
}

// searches for the first occurrence of character c in string s
// goal: used to check if stash already contains a newline '\n'
char	*ft_strchr(const char *s, int c)
{
	// index to walk through string s
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		// if found, return a pointer to that exact character in s
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	// special case: if searching for '\0', return pointer to the null terminator
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

// helper that allocates a valid empty C string "" on the heap
static char	*ft_empty_str(void)
{
	char	*empty;

	empty = malloc(1);
	if (!empty)
		return (NULL);
	empty[0] = '\0';
	return (empty);
}

// allocates and returns a new string made of s1 followed by s2
// goal: join old stash (s1) with newly read buffer (s2)
char	*ft_strjoin(char const *s1, char const *s2)
{
	// newly allocated joined string
	char	*res;
	// index for s1 and res
	size_t	i;
	// index for s2
	size_t	j;

	if (!s1 && !s2)
		return (NULL);
	// if one string is NULL, just duplicate the other one
	if (!s1)
		return (ft_substr(s2, 0, ft_strlen(s2)));
	if (!s2)
		return (ft_substr(s1, 0, ft_strlen(s1)));
	// +1 for the final null terminator '\0'
	res = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!res)
		return (NULL);
	// copy s1 into res
	i = -1;
	while (s1[++i])
		res[i] = s1[i];
	// copy s2 right after s1
	j = 0;
	while (s2[j])
		res[i++] = s2[j++];
	res[i] = '\0';
	return (res);
}

// allocates and returns a substring from s starting at index 'start' of max length 'len'
// goal: used to extract a line or the remaining stash
char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	// newly allocated substring
	char	*res;
	// loop index for copying characters
	size_t	i;
	// total length of s, used to prevent reading past the end of s
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	// if start is past the end of s, return an empty string ""
	if (start >= s_len)
		return (ft_empty_str());
	// clamp len so we don't allocate/copy past the end of s
	if (len > s_len - start)
		len = s_len - start;
	// +1 for '\0'
	res = malloc(len + 1);
	if (!res)
		return (NULL);
	i = 0;
	while (i < len)
	{
		res[i] = s[start + i];
		i++;
	}
	res[i] = '\0';
	return (res);
}
