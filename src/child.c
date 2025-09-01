/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   child.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:15:07 by daflynn           #+#    #+#             */
/*   Updated: 2025/09/01 10:15:13 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_child_process(t_dat *d, char ***cmd, int **fd, size_t i)
{
	t_rdr	r;
	int		len;

	if (!cmd || !cmd[i] || !cmd[i][0])
	{
		ft_cleanup_data(d);
		exit(1);
	}
	len = 0;
	while (cmd[i][len])
		len++;
	ft_memset(&r, 0, sizeof(r));
	if (!ft_validate_segment(cmd[i], 0, len))
		exit(1);
	ft_setup_io(fd, i, d->tot);
	ft_close_pipes(fd, d->tot);
	ft_parse_redirection(cmd[i], &r);
	if (!ft_apply_redirections(&r, &cmd[i]))
	{
		ft_free_redirection(&r);
		ft_cleanup_data(d);
		exit(1);
	}
	ft_exec_command(d, cmd[i]);
}

void	ft_fork_children(t_dat *d, char ***cmd, int **fd)
{
	pid_t	pid;
	size_t	i;

	i = 0;
	while (i < d->tot)
	{
		if (!cmd[i] || !cmd[i][0])
		{
			i++;
			continue ;
		}
		pid = fork();
		if (pid == 0)
			ft_child_process(d, cmd, fd, i);
		else if (pid < 0)
			perror("fork");
		i++;
	}
}

void	ft_wait_children(t_dat *d, int tot)
{
	int	status;
	int	i;

	i = 0;
	while (i < tot)
	{
		wait(&status);
		if (WIFEXITED(status))
			d->last_exit_status = WEXITSTATUS(status);
		i++;
	}
}

void	ft_execute_builtin_in_child(t_dat *d, char **cmd)
{
	if (!ft_strcmp(cmd[0], "pwd"))
		ft_pwd();
	else if (!ft_strcmp(cmd[0], "cd"))
		ft_change_directory(d, 0);
	else if (!ft_strcmp(cmd[0], "echo"))
		ft_echo(cmd, 0);
	else if (!ft_strcmp(cmd[0], "exit"))
		ft_exit(d, 0);
	else if (!ft_strcmp(cmd[0], "env"))
		ft_env(d);
	else if (!ft_strcmp(cmd[0], "unset"))
		ft_unset_multi_var(d, 0);
	else if (!ft_strcmp(cmd[0], "export"))
		ft_export_multi_var(d, 0);
}

void	ft_ex_single_cmd_child(t_dat *d, char *cmd_path, int saved_stdin)
{
	close(saved_stdin);
	cmd_path = ft_get_cmd_path(d, d->xln[0], 0);
	if (!cmd_path)
	{
		ft_cmd_not_found(d->xln[0]);
		exit(1);
	}
	execve(cmd_path, d->xln, d->evs);
	exit(1);
}
