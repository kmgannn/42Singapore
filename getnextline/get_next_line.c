/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kgan <kgan@student.42singapore.sg>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:33:06 by kgan              #+#    #+#             */
/*   Updated: 2026/12/05 15:33:06 by kgan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

// adding newly read() chunk of buffer onto leftover characters within the stash
// stash holds previous/leftover bytes from earlier reads
// buffer holds new chunk read from fd
static char	*ft_append_chunk(char *stash, char *buffer)
{
	// temp pointer to hold new joined string before replacing the stash
	char	*temp;

	// if stash is null, turn it into a valid empty C string
	if (!stash)
	{
		stash = malloc(1);
		// if malloc fails, stop and return null
		if (!stash)
			return (NULL);
		stash[0] = '\0';
	}

	// strjoin given a non-null prefix string to join buffer, hence no errors.
	// new heap string containing stash is allocated followed by buffer
	temp = ft_strjoin(stash, buffer);

	// frees old memory after contents are copied
	free(stash);

	return (temp);
}

// reads from fd in BUFFER_SIZE chunks until a newline '\n' is found or EOF is reached
// goal: make sure stash contains at least one full line (or everything left at EOF)
static char	*ft_read_and_store(int fd, char *stash)
{
	// temporary buffer to hold one chunk of bytes read from fd
	char	*buffer;
	// number of bytes returned by read(): >0 = data, 0 = EOF, -1 = error
	ssize_t	bytes_read;

	// +1 for the null terminator '\0' so buffer can be treated as a C string
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		// comma operator: runs free(stash) first, then returns NULL
		return (free(stash), NULL);
	// initialize to 1 so the while loop runs at least once
	bytes_read = 1;
	// keep reading while there is no '\n' in stash yet AND we haven't hit EOF
	while (!ft_strchr(stash, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		// if read() fails, free both buffer and stash to avoid memory leaks
		if (bytes_read < 0)
			return (free(buffer), free(stash), NULL);
		// null-terminate the chunk so string functions know where it ends
		buffer[bytes_read] = '\0';
		// only append if we actually read at least 1 byte
		if (bytes_read > 0)
			stash = ft_append_chunk(stash, buffer);
		// if ft_append_chunk failed (malloc failed), free buffer and return NULL
		if (!stash && bytes_read > 0)
			return (free(buffer), NULL);
	}
	free(buffer);
	return (stash);
}

// extracts the next line (up to and including '\n', or up to '\0' at EOF) from stash
// goal: return a newly allocated string for just this one line
static char	*ft_extract_line(char *stash)
{
	// index used to find the length of the line
	size_t	i;

	// if stash is NULL or empty, there is no line left to return
	if (!stash || !stash[0])
		return (NULL);
	i = 0;
	// move forward until we hit '\n' or the end of stash '\0'
	while (stash[i] && stash[i] != '\n')
		i++;
	// if we stopped at '\n', include '\n' in the returned line (length i + 1)
	if (stash[i] == '\n')
		return (ft_substr(stash, 0, i + 1));
	// otherwise we hit '\0' (last line without '\n'), return length i
	return (ft_substr(stash, 0, i));
}

// removes the returned line from stash, keeping only the leftover characters for the next call
// goal: update stash so the next get_next_line() call starts right after '\n'
static char	*ft_update_stash(char *stash)
{
	// index to find where the current line ends
	size_t	i;
	// holds the remaining characters after '\n'
	char	*new_stash;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	// if there is no '\n', we already returned everything; free stash and return NULL
	if (!stash[i])
		return (free(stash), NULL);
	// copy everything after '\n' (starting at i + 1) into a new string
	new_stash = ft_substr(stash, i + 1, ft_strlen(stash) - i - 1);
	// free the old stash now that leftovers are copied
	free(stash);
	// if allocation failed or leftovers are empty, free new_stash and return NULL
	if (!new_stash || !new_stash[0])
		return (free(new_stash), NULL);
	return (new_stash);
}

// main function: returns one line per call from file descriptor fd
char	*get_next_line(int fd)
{
	// static so leftover characters persist between calls to get_next_line()
	static char	*stash;
	// the single line we will return to the caller
	char		*line;

	// guard against invalid file descriptor or invalid BUFFER_SIZE
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	// 1. read from fd until stash has a '\n' or hits EOF
	stash = ft_read_and_store(fd, stash);
	if (!stash)
		return (NULL);
	// 2. extract the line to return
	line = ft_extract_line(stash);
	if (!line)
	{
		// free(stash) releases the memory, but stash still holds the old address
		free(stash);
		// MUST set stash = NULL because stash is static: without this, the next
		// get_next_line() call would use a dangling pointer (use-after-free / double-free)
		stash = NULL;
		return (NULL);
	}
	// 3. trim the extracted line off stash, keeping only leftovers
	stash = ft_update_stash(stash);
	return (line);
}
