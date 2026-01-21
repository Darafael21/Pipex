/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: darafael <darafael@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 10:16:46 by darafael          #+#    #+#             */
/*   Updated: 2026/01/21 10:16:46 by darafael         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	px_cmd_not_found(char *cmd, char **cmd_args)
{
	ft_putstr_fd("pipex: ", STDERR_FILENO);
	ft_putstr_fd(cmd, STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	if (cmd_args)
		px_free_split(cmd_args);
	exit(127);
}

static char	*px_prepare_cmd(char *arg, char **envp, char ***cmd_args)
{
	char	*cmd_path;

	*cmd_args = ft_split(arg, ' ');
	if (!(*cmd_args))
		px_error("malloc");
	if (!(*cmd_args)[0] || (*cmd_args)[0][0] == '\0')
		px_cmd_not_found(arg, *cmd_args);
	if (ft_strchr((*cmd_args)[0], '/'))
	{
		if (access((*cmd_args)[0], F_OK) != 0)
		{
			perror((*cmd_args)[0]);
			px_free_split(*cmd_args);
			exit(127);
		}
		cmd_path = ft_strdup((*cmd_args)[0]);
		if (!cmd_path)
			px_error("malloc");
		return (cmd_path);
	}
	cmd_path = px_get_cmd_path((*cmd_args)[0], envp);
	if (!cmd_path)
		px_cmd_not_found((*cmd_args)[0], *cmd_args);
	return (cmd_path);
}

void	child1(t_pipex *px, char **argv, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;
	int		code;

	cmd_path = px_prepare_cmd(argv[2], envp, &cmd_args);
	if (dup2(px->infile, STDIN_FILENO) == -1)
		px_perror("dup2");
	if (dup2(px->fd[1], STDOUT_FILENO) == -1)
		px_perror("dup2");
	px_close_fds(px);
	execve(cmd_path, cmd_args, envp);
	code = 1;
	if (errno == EACCES || errno == EISDIR)
		code = 126;
	else if (errno == ENOENT)
		code = 127;
	perror(cmd_path);
	free(cmd_path);
	px_free_split(cmd_args);
	exit(code);
}

void	child2(t_pipex *px, char **argv, char **envp)
{
	char	**cmd_args;
	char	*cmd_path;
	int		code;

	cmd_path = px_prepare_cmd(argv[3], envp, &cmd_args);
	if (dup2(px->fd[0], STDIN_FILENO) == -1)
		px_perror("dup2");
	if (dup2(px->outfile, STDOUT_FILENO) == -1)
		px_perror("dup2");
	px_close_fds(px);
	execve(cmd_path, cmd_args, envp);
	code = 1;
	if (errno == EACCES || errno == EISDIR)
		code = 126;
	else if (errno == ENOENT)
		code = 127;
	perror(cmd_path);
	free(cmd_path);
	px_free_split(cmd_args);
	exit(code);
}

void	pipex(t_pipex *px, char **argv, char **envp)
{
	px->pid1 = fork();
	if (px->pid1 == -1)
		px_perror("fork");
	if (px->pid1 == 0)
		child1(px, argv, envp);
	px->pid2 = fork();
	if (px->pid2 == -1)
		px_perror("fork");
	if (px->pid2 == 0)
		child2(px, argv, envp);
	close(px->fd[0]);
	close(px->fd[1]);
}
