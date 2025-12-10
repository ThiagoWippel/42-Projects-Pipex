/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thiago <thiago@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/12/10 03:04:42 by thiago           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <stdio.h>
# include <string.h>
# include <errno.h>

typedef struct s_pipex
{
	int		infile;
	int		outfile;
	int		pipe_fd[2];
	char	**paths;
	char	**envp;
	pid_t	pid1;
	pid_t	pid2;
}	t_pipex;

void	pipex(t_pipex *data, char **argv);
void	child_process(t_pipex *data, char *cmd);
void	parent_process(t_pipex *data, char *cmd);

char	*find_path(char *cmd, char **envp);
char	**get_paths(char **envp);
char	*build_cmd_path(char *path, char *cmd);

void	free_split(char **split);
void	error_exit(char *msg);
void	cleanup(t_pipex *data);
int		open_file(char *file, int flags, int mode);

char	**ft_split(char const *s, char c);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strdup(const char *s);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	ft_strlen(const char *s);

size_t	count_words(char const *s, char c);
char	*get_word(char const *s, char c);
void	free_array(char **array, size_t size);

#endif