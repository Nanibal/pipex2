/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nayala <nayala@student.42madrid.com>       #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025-09-22 08:17:18 by nayala            #+#    #+#             */
/*   Updated: 2025-09-22 08:17:18 by nayala           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "pipex.h"

//Divide the commands in arguments
//find the complete route
//Execute using execve 
void	execute_cmd(char *cmd, char **envp)
{
	char	**args;
	char	*path;

	if (!cmd || !*cmd || !cmd[0])
		(print_error_bash(ERR_CMD_BASH, "empty command"), exit(127));
	args = ft_split(cmd, ' ');
	if (!args || !args[0])
	{
		if (args)
			free_array(args);
		(print_error_bash(ERR_CMD_BASH, "empty command"), exit(127));
	}
	path = find_cmd_path(args[0], envp);
	if (!path)
		(print_error_bash(ERR_CMD_BASH, args[0]), free_array(args), exit(127));
	if (execve(path, args, envp) < 0)
	{
		print_error(ERR_EXECVE, args[0]);
		free(path);
		free_array(args);
		exit(126);
	}
}

//Extract PATH from envioronment variable
char	*get_path_from_env(char **envp)
{
	int	i;

	i = 0;
	while (envp[i] && ft_strncmp(envp[i], "PATH=", 5) != 0)
		i++;
	if (!envp[i])
		return (NULL);
	return (envp[i] + 5);
}

//Search for command in PATH directories
char	*search_in_paths(char *cmd, char **paths)
{
	char	*path;
	char	*tmp;
	int		i;

	if (!cmd || !*cmd)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		tmp = ft_strjoin(paths[i], "/");
		if (!tmp)
			return (NULL);
		path = ft_strjoin(tmp, cmd);
		free(tmp);
		if (!path)
			return (NULL);
		if (access(path, X_OK) == 0)
			return (path);
		free (path);
		i++;
	}
	return (NULL);
}

//Finds full PATH to excutable command
char	*find_cmd_path(char *cmd, char **envp)
{
	char	*path_env;
	char	**paths;
	char	*result;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, X_OK) == 0)
			return (ft_strdup(cmd));
		return (NULL);
	}
	path_env = get_path_from_env(envp);
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	result = search_in_paths(cmd, paths);
	free_array(paths);
	return (result);
}
/* char	*find_cmd_path(char *cmd, char **envp)
{
	char	*path_env;
	char	**paths;
	char	*result;

	if (!cmd || !*cmd)
		return (NULL);
	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	path_env = get_path_from_env(envp);
	if (!path_env)
		return (NULL);
	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	result = search_in_paths(cmd, paths);
	free_array (paths);
	return (result);
} */

//FIND THE COMMAND ROUTE
//Search the command in the PATH routes of the system
//verify if is a absolute/relative route
/* char	*find_cmd_path(char *cmd, char **envp)
{
	char	**paths;
	char	*path;
	char	*tmp;
	int		i;

	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	i = 0;
	while (envp[i] && ft_strncmp(envp[i], "PATH=", 5))
		i++;
	if (!envp[i])
		return (NULL);
	paths = ft_split(envp[i] + 5, ':');
	if (!paths)
		return (NULL);
	i = -1;
	while (paths[++i])
	{
		tmp = ft_strjoin(paths[i], "/");
		path = ft_strjoin(tmp, cmd);
		free(tmp);
		if (access(path, X_OK) == 0)
			return (free_array(paths), path);
		free(path);
	}
	return (free_array(paths), NULL);
} */
