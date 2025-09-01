/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:25:01 by daflynn           #+#    #+#             */
/*   Updated: 2025/09/01 10:25:10 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_handle_heredoc(char *delim, char *line)
{
	int		pipefd[2];
	pid_t	pid;
	int		saved_stdin;

	saved_stdin = dup(STDIN_FILENO);
	if (pipe(pipefd) == -1)
	{
		perror("pipe");
		close(saved_stdin);
		return (0);
	}
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		close(saved_stdin);
		return (0);
	}
	if (pid == 0)
		ft_heredoc_child(delim, line, pipefd);
	return (ft_heredoc_parent(pipefd, pid, saved_stdin));
}

int	ft_heredoc_parent(int *pipefd, pid_t pid, int saved_stdin)
{
	int	status;

	saved_stdin = dup(STDIN_FILENO);
	close(pipefd[1]);
	waitpid(pid, &status, 0);
	ft_set_main_signals();
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(pipefd[0]);
		dup2(saved_stdin, STDIN_FILENO);
		close(saved_stdin);
		return (0);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		close(pipefd[0]);
		dup2(saved_stdin, STDIN_FILENO);
		close(saved_stdin);
		return (0);
	}
	dup2(pipefd[0], STDIN_FILENO);
	close(pipefd[0]);
	close(saved_stdin);
	return (1);
}

void	ft_heredoc_child(char *delim, char *line, int *pipefd)
{
	ft_set_heredoc_signals();
	close(pipefd[0]);
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		write(pipefd[1], line, strlen(line));
		write(pipefd[1], "\n", 1);
		free(line);
	}
	close(pipefd[1]);
	exit(0);
}
