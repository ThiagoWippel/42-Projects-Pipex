/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: twippel- <twippel-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/03 00:00:00 by student           #+#    #+#             */
/*   Updated: 2025/12/11 15:10:28 by twippel-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	execute_cmd(char *cmd, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;

	cmd_args = ft_split(cmd, ' ');
	if (!cmd_args || !cmd_args[0])
		error_exit("Command parsing failed");
	cmd_path = find_path(cmd_args[0], envp);
	if (!cmd_path)
	{
		free_split(cmd_args);
		error_exit("Command not found");
	}
	if (execve(cmd_path, cmd_args, envp) == -1)
	{
		free(cmd_path);
		free_split(cmd_args);
		error_exit("Command execution failed");
	}
}

void	child_process(t_pipex *data, char *cmd)
{
	if (data->infile == -1)
	{
		close(data->pipe_fd[0]);
		close(data->pipe_fd[1]);
		error_exit("Infile error");
	}
	if (dup2(data->infile, STDIN_FILENO) == -1)
		error_exit("Dup2 infile failed");
	if (dup2(data->pipe_fd[1], STDOUT_FILENO) == -1)
		error_exit("Dup2 pipe write failed");
	close(data->pipe_fd[0]);
	close(data->pipe_fd[1]);
	close(data->infile);
	if (data->outfile != -1)
		close(data->outfile);
	execute_cmd(cmd, data->envp);
}

void	parent_process(t_pipex *data, char *cmd)
{
	if (data->outfile == -1)
	{
		close(data->pipe_fd[0]);
		close(data->pipe_fd[1]);
		error_exit("Outfile error");
	}
	if (dup2(data->pipe_fd[0], STDIN_FILENO) == -1)
		error_exit("Dup2 pipe read failed");
	if (dup2(data->outfile, STDOUT_FILENO) == -1)
		error_exit("Dup2 outfile failed");
	close(data->pipe_fd[0]);
	close(data->pipe_fd[1]);
	close(data->outfile);
	if (data->infile != -1)
		close(data->infile);
	execute_cmd(cmd, data->envp);
}

void	pipex(t_pipex *data, char **argv)
{
	data->pid1 = fork();
	if (data->pid1 == -1)
		error_exit("Fork 1 failed");
	if (data->pid1 == 0)
		child_process(data, argv[2]);
	data->pid2 = fork();
	if (data->pid2 == -1)
		error_exit("Fork 2 failed");
	if (data->pid2 == 0)
		parent_process(data, argv[3]);
}
