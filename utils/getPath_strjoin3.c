/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getPath_strjoin3.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yettalib <yettalib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 18:48:04 by yettalib          #+#    #+#             */
/*   Updated: 2025/08/06 16:36:46 by yettalib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../execution/execution.h"

// char	*get_path(void)
// {
// 	char	*path;

// 	path = getenv("PATH");
// 	if (path != NULL)
// 		return (path);
// 	else
// 		return (NULL);
// }

char	*ft_strjoin3(char *s1, char *s2, char *s3)
{
	char	*temp;
	char	*result;

	temp = ft_strjoin(s1, s2);
	if (!temp)
		return (NULL);
	result = ft_strjoin(temp, s3);
	free(temp);
	return (result);
}

void	clean_string_array(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	if ((s1 == NULL || s2 == NULL) && n == 0)
		return (0);
	while ((s1[i] || s2[i]) && i < n)
	{
		if ((unsigned char)s1[i] != (unsigned char)s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}

char	*ft_strrchr(const char *s, int c)
{
	char		ch;
	const char	*last_occr;

	last_occr = NULL;
	ch = (char)c;
	while (*s)
	{
		if (*s == ch)
			last_occr = s;
		s++;
	}
	if (ch == '\0')
		return ((char *)s);
	return ((char *)last_occr);
}
