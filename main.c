/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nayala <nayala@student.42madrid.com>       #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-22 08:17:14 by nayala            #+#    #+#             */
/*   Updated: 2025-09-22 08:17:14 by nayala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

//open input file (read only)
//open/create output file (write only / truncate if exists)
void	init_pipex(t_pipex *pipex, char **argv)
{
	pipex->infile = open(argv[1], O_RDONLY);
	if (pipex->infile < 0)
	{
		if (access(argv[1], F_OK) == 0)
			print_error("Permission denied", argv[1]);
		else
			print_error("No such file or directory", argv[1]);
	}
	pipex->outfile = open(argv[4], O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (pipex->outfile < 0)
	{
		if (access(argv[4], F_OK) == 0)
			print_error("Permission denied", argv[4]);
		else
			print_error("No such file or directory", argv[4]);
	}
	if (pipe(pipex->pipefd) < 0)
		handle_error(ERR_PIPE, NULL, 1);
}

//create pipe for communication between process
//create first child and execute cmd1
//create second child and execute cmd2
void	create_children(t_pipex *pipex, char **argv, char **envp)
{
	pipex->pid1 = fork();
	if (pipex->pid1 < 0)
		handle_error("Fork", NULL, 1);
	if (pipex->pid1 == 0)
		first_child(pipex, argv, envp);
	safe_close(pipex->pipefd[1]);
	pipex->pid2 = fork();
	if (pipex->pid2 < 0)
		handle_error("Fork", NULL, 1);
	if (pipex->pid2 == 0)
		second_child(pipex, argv, envp);
}

//orchestrates the entire pipex process
//check te correct number of arguments
//Parent: close pipe ends and wait for children to finish
int	main(int argc, char **argv, char **envp)
{
	t_pipex	pipex;
	int		status1;
	int		status2;

	status1 = 0;
	status2 = 0;
	if (argc != 5)
		handle_error(ERR_INPUT, NULL, 1);
	if (!argv[2] || !*argv[2] || !argv[3] || !*argv[3])
		handle_error(ERR_CMD, "empty command", 127);
	init_pipex(&pipex, argv);
	create_children(&pipex, argv, envp);
	safe_close(pipex.pipefd[0]);
	safe_close(pipex.pipefd[1]);
	waitpid(pipex.pid1, &status1, 0);
	waitpid(pipex.pid2, &status2, 0);
	cleanup(&pipex);
	if (WIFEXITED(status2))
		return (WEXITSTATUS(status2));
	if (WIFEXITED(status1))
		return (WEXITSTATUS(status1));
	return (0);
}

//Handle cmd1 execution
//Close Write end of pipe
//Redirect stdin to read from input file
//Redirect stdout to write to pipe
//close unused fds
//execute cmd1
void	first_child(t_pipex *pipex, char **argv, char **envp)
{
	safe_close(pipex->pipefd[0]);
	if (pipex->infile < 0)
	{
		safe_close(pipex->pipefd[1]);
		safe_close(pipex->outfile);
		exit(0);
	}
	if (!argv[2] || !*argv[2])
	{
		print_error(ERR_CMD, "empty command");
		safe_close(pipex->pipefd[1]);
		safe_close(pipex->infile);
		safe_close(pipex->outfile);
		exit(127);
	}
	if (dup2(pipex->infile, STDIN_FILENO) < 0)
		handle_error("Dup2", NULL, 1);
	if (dup2(pipex->pipefd[1], STDOUT_FILENO) < 0)
		handle_error("Dup2", NULL, 1);
	safe_close(pipex->pipefd[1]);
	safe_close(pipex->infile);
	safe_close(pipex->outfile);
	execute_cmd(argv[2], envp);
}

//Handle cmd2 execution
//Close Write end of pipe
//Redirect stdin to read from input file
//Redirect stdout to write to pipe
//close unused fds
//execute cmd2
void	second_child(t_pipex *pipex, char **argv, char **envp)
{
	safe_close(pipex->pipefd[1]);
	if (dup2(pipex->pipefd[0], STDIN_FILENO) < 0)
		handle_error("Dup2", NULL, 1);
	if (pipex->outfile < 0)
	{
		safe_close(pipex->pipefd[0]);
		safe_close(pipex->infile);
		exit(1);
	}
	if (dup2(pipex->outfile, STDOUT_FILENO) < 0)
		handle_error("Dup2", NULL, 1);
	safe_close(pipex->pipefd[0]);
	safe_close(pipex->outfile);
	safe_close(pipex->infile);
	execute_cmd(argv[3], envp);
}
