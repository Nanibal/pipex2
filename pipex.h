/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nayala <nayala@student.42madrid.com>       #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-22 08:17:01 by nayala            #+#    #+#             */
/*   Updated: 2025-09-22 08:17:01 by nayala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PIPEX_H
# define PIPEX_H
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <sys/wait.h>
# include "libft/libft.h"

# define ERR_INPUT "Invalid number of arguments\n"
# define ERR_INFILE "No such file or directory"
# define ERR_OUTFILE "permission denied"
# define ERR_PIPE "pipe failed"
# define ERR_CMD_BASH "No such file or directory"
# define ERR_CMD "command not found"
# define ERR_EXECVE "execution failed"

typedef struct s_pipex
{
	int		infile;
	int		outfile;
	int		pipefd[2];
	pid_t	pid1;
	pid_t	pid2;
	char	**cmd1_args;
	char	**cmd2_args;
	char	**cmd1_path;
	char	**cmd2_path;
}	t_pipex;

void	execute_cmd(char *cmd, char **envp);
char	*find_cmd_path(char *cmd, char **envp);
void	print_error(char *msg, char *detail);
void	print_error_bash(char *msg, char *detail);
void	free_array(char **arr);
void	handle_error(char *msg, char *detail, int exit_code);
void	cleanup(t_pipex *pipex);
void	safe_close(int fd);
void	first_child(t_pipex *pipex, char **argv, char **envp);
void	second_child(t_pipex *pipex, char **argv, char **envp);
char	*get_path_from_env(char **envp);
char	*search_in_paths(char *cmd, char **paths);
#endif