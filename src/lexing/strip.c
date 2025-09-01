/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strip.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: daflynn <daflynn@student.42berlin.de>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/01 09:19:39 by daflynn           #+#    #+#             */
/*   Updated: 2025/09/01 11:32:37 by daflynn          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_strip_surrounding_quotes(char *s)
{
	size_t	len;
	size_t	j;

	len = ft_strlen(s);
	if (len >= 2 && ((s[0] == '"' && s[len - 1] != '"') || (s[0] == '\''
				&& s[len - 1] != '\'')))
		return ;
	if (len >= 2 && ((s[0] == '"' && s[len - 1] == '"') || (s[0] == '\''
				&& s[len - 1] == '\'')))
	{
		j = 1;
		while (j < len - 1)
		{
			s[j - 1] = s[j];
			j++;
		}
		s[j - 1] = '\0';
	}
}

void	ft_strip_quotes_from_xln(t_dat *d)
{
	size_t	i;

	i = 0;
	if (!d || !d->xln)
		return ;
	while (d->xln[i])
	{
		if (d->xln[i])
		{
			ft_strip_surrounding_quotes(d->xln[i]);
			ft_strip_quotes_after_equal(d->xln[i]);
		}
		i++;
	}
}
