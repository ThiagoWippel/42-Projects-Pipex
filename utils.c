/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thiago <thiago@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/12/10 03:07:27 by thiago           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	free_split(char **split)
{
	int	i;

	if (!split)
		return ;
	i = 0;
	while (split[i])
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	error_exit(char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

void	cleanup(t_pipex *data)
{
	if (data->paths)
		free_split(data->paths);
	if (data->infile != -1)
		close(data->infile);
	if (data->outfile != -1)
		close(data->outfile);
}

int	open_file(char *file, int flags, int mode)
{
	int	fd;

	if (flags & O_CREAT)
		fd = open(file, flags, mode);
	else
		fd = open(file, flags);
	return (fd);
}
