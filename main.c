/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twippel- <twippel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/12/11 15:10:15 by twippel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	init_pipex(t_pipex *data, char **argv, char **envp)
{
	data->infile = open_file(argv[1], O_RDONLY, 0);
	data->outfile = open_file(argv[4], O_WRONLY | O_CREAT | O_TRUNC, 0644);
	data->envp = envp;
	data->paths = get_paths(envp);
	data->pid1 = -1;
	data->pid2 = -1;
	if (pipe(data->pipe_fd) == -1)
		error_exit("Pipe creation failed");
}

static void	validate_args(int argc)
{
	if (argc != 5)
	{
		write(2, "Usage: ./pipex infile cmd1 cmd2 outfile\n", 41);
		exit(EXIT_FAILURE);
	}
}

static int	wait_children(t_pipex *data)
{
	int	status1;
	int	status2;
	int	exit_code;

	status1 = 0;
	status2 = 0;
	exit_code = 0;
	close(data->pipe_fd[0]);
	close(data->pipe_fd[1]);
	if (data->pid1 > 0)
		waitpid(data->pid1, &status1, 0);
	if (data->pid2 > 0)
		waitpid(data->pid2, &status2, 0);
	if (WIFEXITED(status1) && WEXITSTATUS(status1) != 0)
		exit_code = WEXITSTATUS(status1);
	if (WIFEXITED(status2) && WEXITSTATUS(status2) != 0)
		exit_code = WEXITSTATUS(status2);
	return (exit_code);
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	data;
	int		exit_code;

	validate_args(argc);
	init_pipex(&data, argv, envp);
	pipex(&data, argv);
	exit_code = wait_children(&data);
	cleanup(&data);
	return (exit_code);
}
