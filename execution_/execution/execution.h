/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execution.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yettalib <yettalib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 11:58:42 by yettalib          #+#    #+#             */
/*   Updated: 2025/08/07 18:06:06 by yettalib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTION_H
# define EXECUTION_H

# include <sys/ioctl.h>
# include <stdio.h>
# include <signal.h>
# include <stdlib.h>
# include <string.h>
# include <stdbool.h>
# include <unistd.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <errno.h>
# include <sys/stat.h>
# include <fcntl.h>
# include <limits.h>
# include <readline/readline.h>
# include <termios.h>
#include <readline/history.h>

# define IN     0
# define OUT    1
# define APPEND 2
# define MAX_HEREDOCS 16
# define NAME_OF_HEREDOC "/tmp/.heredoc_file"
# define EXIT_STATUS "$?"

extern int	g_sig;

typedef struct s_env
{
	char			*key;
	char			*kv;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC,
	TOKEN_END
}	t_token_type;

typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

typedef struct s_redir
{
	t_token_type	type;
	// char			*target;
	// char			*target;
	char			*target;
	int				fd;
	int				ambiguous_flag;
	int				should_expand;
	struct s_redir	*next;
}					t_redir;

typedef struct s_cmd
{
	//  char			*line;
	char			**args;
	t_redir			*redirs;
	struct s_cmd	*next;
	int				pipe_in;//remove
	int				pipe_out;//remove
	t_env			*env;
}					t_cmd;

typedef struct global_struct
{
	int		last_exit_status;
	t_env	*env;
	t_token	*tokens;
	t_cmd	*cmds;
}			t_global_struct;

//helpers_env
char	*ft_itoa(int nbr);
char	*join_kv(const char *key, const char *val);
t_env	*build_minimal_env(void);
char	*get_env_value(t_env *env, const char *key);
void	set_env(t_env **env, const char *key, const char *value);
char	**env_to_array(t_env *env);
t_env	*create_env_node(const char *kv);
void	free_env_list(t_env *env);
char	*join_paths(const char *base, char *rel);

//split_strjoin_utils
char	**ft_split(char const *s, char c);
char	*ft_strjoin(char const *s1, char const *s2);

//builtins_check
int		execute_builtin(char **args, t_env **env);
int		check_builtin(char *cmd);

//utils builtins
t_env	*create_env_node(const char *str);
void	free_env_list(t_env *env);
size_t	ft_strlen(const char *str);

//builtins
int		cd_command(int argc, char **argv, t_env **env);
void	my_echo(int argc, char *argv[]);
int		pwd_command(t_env *env);
int		ft_exit(char **args, int must_exit_);
int		ft_unset(char **args, t_env **env);
void	print_env(char **env_array);
void	builtin_env(t_env *env);

//execute commandes
// void	execute_command(t_cmd *cmd_head, int *exit_status);
void	execute_command(t_cmd *cmd_head, int *exit_status, char **herdocs, t_env **env);

//rederections
int		ft_wait(pid_t *last_pid);
int		handle_redirections(t_cmd *cmd);

//unset utils
void	delete_env_variable(char *key, t_env **env);
int		ft_strcmp(const char *s1, const char *s2);
char	*ft_strdup_safe(const char *s);

//signals
void	setup_signals(void);

//getPath_strjoin3
char	*ft_strjoin3(char *s1, char *s2, char *s3);
void	clean_string_array(char **arr);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strrchr(const char *s, int c);

//utils
void	*ft_memcpy(void *dest, const void *src, size_t n);
char	*ft_strchr(const char *str, int character);
int		ft_isalpha(int c);
int		ft_isalnum(int c);
int		ft_isdigit(int c);

//strdup_strlen_utils
void	ft_putstr_fd(char *s, int fd);
char	*ft_strdup(const char *s1);
size_t	ft_strlen(const char *str);
void	ft_putendl_fd(char *s, int fd);

char	*handle_heredoc_input(t_redir *redir, char **heredocs, int index);
void	herdocs_clean(char **heredocs, int count);
void	herdocs_prepare(t_cmd *cmd_list, char **heredoc);
char	**herdoc_init(t_redir *redir);
int		count_heredocs(t_redir *redir);
void exit_status_set(int status);
int	*exit_status_get(void);
// int    exit_status_(int status, int flag);

#endif
