/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 10:07:05 by daflynn           #+#    #+#             */
/*   Updated: 2025/09/01 10:07:16 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_ex_single_cmd_parent(t_dat *d, pid_t pid, int saved_stdin)
{
	ft_get_exit_stat(d, pid);
	if (dup2(saved_stdin, STDIN_FILENO) < 0)
		perror("dup2");
	close(saved_stdin);
}

int	ft_ex_single_cmd_setup(t_dat *d, t_rdr *r, int *saved_stdin)
{
	*saved_stdin = dup(STDIN_FILENO);
	if (*saved_stdin < 0)
	{
		perror("dup");
		return (0);
	}
	ft_set_no_pipe_child_signals(d);
	ft_parse_redirection(d->xln, r);
	if (!ft_apply_sing_redirections(r, d->xln))
	{
		close(*saved_stdin);
		return (0);
	}
	return (1);
}

void	ft_ex_single_cmd(t_dat *d, char *cmd_path)
{
	t_rdr	r;
	pid_t	pid;
	int		saved_stdin;

	if (ft_handle_builtin(d, d->st))
		return ;
	if (!ft_ex_single_cmd_setup(d, &r, &saved_stdin))
		return ;
	pid = fork();
	if (pid == 0)
		ft_ex_single_cmd_child(d, cmd_path, saved_stdin);
	else if (pid > 0)
		ft_ex_single_cmd_parent(d, pid, saved_stdin);
	else
		perror("fork");
	ft_set_main_signals();
}

void	ft_exec_command(t_dat *d, char **cmd)
{
	char	*cmd_path;

	if (!cmd || !cmd[0])
		exit(127);
	if (ft_is_builtin(cmd[0]))
	{
		ft_execute_builtin_in_child(d, cmd);
		exit(d->last_exit_status);
	}
	cmd_path = ft_get_cmd_path(d, cmd[0], 0);
	if (!cmd_path)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd[0], 2);
		ft_putendl_fd(": command not found", 2);
		exit(127);
	}
	execve(cmd_path, cmd, d->evs);
	free(cmd_path);
	perror("execve");
	exit(1);
}

void	ft_external_functions(t_dat *data, char *line)
{
	char	***cmd;
	int		n;

	(void)line;
	if (!data || !data->xln || !data->xln[0])
		return ;
	if (!ft_validate_syntax(data->xln))
		return ;
	ft_list_to_env_array(data);
	n = ft_count_pipes(data->xln);
	if (n > 0)
	{
		cmd = ft_parse_cmd(data, 0, 0, 0);
		if (!cmd)
			return (ft_external_functions(data, line));
		ft_execute_pipeline(data, cmd);
		ft_clean_cmd(cmd);
	}
	else
		ft_ex_single_cmd(data, NULL);
	ft_free_string_array(data->evs);
	data->evs = NULL;
}
