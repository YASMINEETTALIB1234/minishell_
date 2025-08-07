/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_heredoc.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yettalib <yettalib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/31 17:08:58 by yettalib          #+#    #+#             */
/*   Updated: 2025/08/07 18:06:06 by yettalib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

int	count_heredocs(t_redir *redir)
{
	int	count;

	count = 0;
	while (redir)
	{
		if (redir->type == TOKEN_HEREDOC)
			count++;
		redir = redir->next;
	}
	return (count);
}

void	process_heredocs_for_command(t_cmd *cmd, char **heredoc, int *index)
{
	t_redir	*redir;
	char	*target;

	redir = cmd->redirs;
	while (redir)
	{
		if (redir->type == TOKEN_HEREDOC)
		{
			target = handle_heredoc_input(redir, heredoc, *index);
			if (!target)
				return ;
			redir->target = target;
			(*index)++;
		}
		redir = redir->next;
	}
}

void	herdocs_prepare(t_cmd *cmd_list, char **heredoc)
{
	int		heredoc_index;

	heredoc_index = 0;
	while (cmd_list)
	{
		process_heredocs_for_command(cmd_list, heredoc, &heredoc_index);
		cmd_list = cmd_list->next;
	}
}

void	herdocs_clean(char **heredocs, int count)
{
	int	i;

	i = 0;
	if (!heredocs)
		return ;
	while (i < count)
	{
		if (heredocs[i])
		{
			unlink(heredocs[i]);
			heredocs[i] = NULL;
		}
		i++;
	}
}
