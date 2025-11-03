/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nayala <nayala@student.42madrid.com>       #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-10-28 08:41:05 by nayala            #+#    #+#             */
/*   Updated: 2025-10-28 08:41:05 by nayala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

void	free_array(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
		free(arr[i++]);
	free(arr);
}

//Show error message and end the program
//specify the out code
void	handle_error(char *msg, char *detail, int exit_code)
{
	write(2, "pipex: ", 7);
	write(2, msg, ft_strlen(msg));
	if (detail)
	{
		write(2, ": ", 2);
		write(2, detail, ft_strlen(detail));
	}
	write(2, "\n", 1);
	exit(exit_code);
}

//Handel error withour ending program
void	print_error(char *msg, char *detail)
{
	write(2, "pipex: ", 7);
	write(2, msg, ft_strlen(msg));
	if (detail)
	{
		write(2, ": ", 2);
		write(2, detail, ft_strlen(detail));
	}
	write(2, "\n", 1);
}

void	safe_close(int fd)
{
	if (fd >= 0)
		close(fd);
}

//Close fd
void	cleanup(t_pipex *pipex)
{
	safe_close(pipex->infile);
	safe_close(pipex->outfile);
	safe_close(pipex->pipefd[0]);
	safe_close(pipex->pipefd[1]);
}
