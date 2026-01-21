/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: darafael <darafael@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 10:16:54 by darafael          #+#    #+#             */
/*   Updated: 2026/01/21 10:16:54 by darafael         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	init_pipex(t_pipex *px)
{
	px->out_open_failed = 0;
	px->infile = -1;
	px->outfile = -1;
	px->fd[0] = -1;
	px->fd[1] = -1;
	px->pid1 = -1;
	px->pid2 = -1;
}

static void	open_files(t_pipex *px, char **argv)
{
	px->infile = open(argv[1], O_RDONLY);
	if (px->infile < 0)
	{
		perror(argv[1]);
		px->infile = open("/dev/null", O_RDONLY);
		if (px->infile < 0)
			px_perror("open /dev/null");
	}
	px->outfile = open(argv[4], O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (px->outfile < 0)
	{
		perror(argv[4]);
		px->out_open_failed = 1;
		px->outfile = open("/dev/null", O_WRONLY);
		if (px->outfile < 0)
			px_perror("open /dev/null");
	}
}

static int	wait_children_and_get_exit_code(t_pipex *px)
{
	int		status;
	int		exit_code;
	pid_t	pid;
	int		reaped;

	exit_code = 1;
	reaped = 0;
	while (reaped < 2)
	{
		pid = waitpid(-1, &status, 0);
		if (pid == -1)
			px_perror("waitpid");
		if (pid == px->pid2)
		{
			if (WIFEXITED(status))
				exit_code = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				exit_code = 128 + WTERMSIG(status);
			else
				exit_code = 1;
		}
		reaped++;
	}
	return (exit_code);
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	px;
	int		exit_code;

	if (argc != 5)
		px_error("./pipex file1 'cmd1' 'cmd2' file2");
	init_pipex(&px);
	open_files(&px, argv);
	if (pipe(px.fd) == -1)
		px_perror("pipe");
	pipex(&px, argv, envp);
	exit_code = wait_children_and_get_exit_code(&px);
	if (px.out_open_failed)
		exit_code = 1;
	px_close_fds(&px);
	return (exit_code);
}
