/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 11:10:46 by daflynn           #+#    #+#             */
/*   Updated: 2025/09/01 11:10:53 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_apply_sing_redirections(t_rdr *r, char **tok)
{
	int	result;

	result = 1;
	if (r->in_file && !ft_redir_in(r->in_file))
		result = 0;
	if (r->out_file && !ft_redir_out(r->out_file))
		result = 0;
	if (r->append_file && !ft_redir_append(r->append_file))
		result = 0;
	if (r->heredoc_delim && !ft_handle_heredoc(r->heredoc_delim, NULL))
		result = 0;
	ft_free_redirection(r);
	if (result)
		return (ft_remove_sing_redirections(tok, 0, 0));
	else
		return (0);
}

int	ft_apply_redirections(t_rdr *r, char ***cmd)
{
	if (r->in_file && !ft_redir_in(r->in_file))
		return (0);
	if (r->out_file && !ft_redir_out(r->out_file))
		return (0);
	if (r->append_file && !ft_redir_append(r->append_file))
		return (0);
	if (r->heredoc_delim && !ft_handle_heredoc(r->heredoc_delim, NULL))
		return (0);
	ft_free_redirection(r);
	return (ft_remove_redirections(cmd, 0, 0));
}
