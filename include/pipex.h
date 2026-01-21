/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: darafael <darafael@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 11:38:41 by darafael          #+#    #+#             */
/*   Updated: 2026/01/14 11:38:41 by darafael         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <stdio.h>
# include <errno.h>

typedef struct s_pipex
{
	int		infile;
	int		outfile;
	int		out_open_failed;
	int		fd[2];
	pid_t	pid1;
	pid_t	pid2;
}	t_pipex;

void	pipex(t_pipex *px, char **argv, char **envp);
void	child1(t_pipex *px, char **argv, char **envp);
void	child2(t_pipex *px, char **argv, char **envp);
char	*px_get_cmd_path(char *cmd, char **envp);
void	px_error(char *msg);
void	px_perror(char *msg);
void	px_free_split(char **tab);
void	px_close_fds(t_pipex *px);
char	*ft_strjoin(char const *s1, char const *s2);
void	ft_putstr_fd(char const *s, int fd);
size_t	ft_strlen(const char *s);
char	*ft_strdup(const char *s);
char	*ft_strchr(const char *s, int c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	**ft_split(char const *s, char c);
void	ft_putchar_fd(char c, int fd);
char	*ft_substr(char const *s, unsigned int start, size_t len);

#endif
