/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twippel- <twippel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/12/11 15:10:07 by twippel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static char	**allocate_array(size_t words)
{
	char	**array;

	array = malloc(sizeof(char *) * (words + 1));
	return (array);
}

static const char	*skip_delimiter(const char *s, char c)
{
	while (*s && *s == c)
		s++;
	return (s);
}

char	**ft_split(char const *s, char c)
{
	char	**array;
	size_t	words;
	size_t	i;

	if (!s)
		return (NULL);
	words = count_words(s, c);
	array = allocate_array(words);
	if (!array)
		return (NULL);
	i = 0;
	while (i < words)
	{
		s = skip_delimiter(s, c);
		array[i] = get_word(s, c);
		if (!array[i])
			return (free_array(array, i), NULL);
		while (*s && *s != c)
			s++;
		i++;
	}
	array[i] = NULL;
	return (array);
}
