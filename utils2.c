/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nayala <nayala@student.42madrid.com>       #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-11-03 14:56:20 by nayala            #+#    #+#             */
/*   Updated: 2025-11-03 14:56:20 by nayala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

void	print_error_bash(char *msg, char *detail)
{
	write(2, "bash: ", 6);
	if (detail)
	{
		write(2, detail, ft_strlen(detail));
		write(2, ": ", 2);
	}
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
}

int	command_exists(char *cmd, char **envp)
{
	char	**args;
	char	*path;
	int		exists;

	if (!cmd || !*cmd)
		return (0);
	args = ft_split(cmd, ' ');
	if (!args || !args[0])
	{
		if (args)
			free_array(args);
		return (0);
	}
	path = find_cmd_path(args[0], envp);
	exists = (path != NULL);
	if (path)
		free(path);
	free_array(args);
	return (exists);
}
