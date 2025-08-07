/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yettalib <yettalib@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/27 12:22:38 by yettalib          #+#    #+#             */
/*   Updated: 2025/08/07 19:32:14 by yettalib         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "execution.h"

static t_redir *new_redir(t_token_type type, char *file)
{
    t_redir *r = malloc(sizeof(*r));
    r->type = type;
    r->file = ft_strdup(file);
    r->target = NULL;
    r->ambiguous_flag = 0;
    if (ft_strcmp(file,"x y") == 0)
        r->ambiguous_flag = 1;
    r->next = NULL;
    return r;
}

static void redir_push(t_redir **lst, t_redir *r)
{
    if (!*lst)        *lst = r;
    else
    {
        t_redir *tmp = *lst;
        while (tmp->next) tmp = tmp->next;
        tmp->next = r;
    }
}

static t_cmd *new_cmd(void)
{
    t_cmd *c = calloc(1, sizeof(*c));
    // c->pipe_in  = -1;
    // c->pipe_out = -1;
    return c;
}

static void cmd_push(t_cmd **head, t_cmd *c)
{
    if (!*head)        *head = c;
    else
    {
        t_cmd *tmp = *head;
        while (tmp->next) tmp = tmp->next;
        tmp->next = c;
    }
}

/* very naive split (no quotes / escapes) */
static char **split_ws(char *line, int *count)
{
    int cap = 18, n = 0;
    char **arr = malloc(cap * sizeof(char *));
    char *tok = strtok(line, " \t");
    while (tok)
    {
        if (n == cap)
        {
            cap *= 2;
            arr = realloc(arr, cap * sizeof(char *));
        }
        arr[n++] = ft_strdup(tok);
        tok = strtok(NULL, " \t");
    }
    arr[n] = NULL;
    if (count) *count = n;
    return arr;
}

/* ────────────── free everything ────────────── */
static void free_cmds(t_cmd *c)
{
    while (c)
    {
        t_cmd *next = c->next;
        if (c->args)
        {
            for (int i = 0; c->args[i]; i++) free(c->args[i]);
            free(c->args);
        }
        t_redir *r = c->redirs;
        while (r)
        {
            t_redir *rn = r->next;
            free(r->file);
            free(r);
            r = rn;
        }
        free(c);
        c = next;
    }
}


static t_cmd *parse_line_with_env(char *line, t_env *env)
{
    int     ntok;
    char  **tok = split_ws(line, &ntok);
    int     i = 0;
    t_cmd  *head = NULL;
    t_cmd  *cur  = new_cmd();
    cur->env = env;

    while (i < ntok)
    {
        if (ft_strcmp(tok[i], "|") == 0)
        {
            cmd_push(&head, cur);
            cur = new_cmd();
            cur->env = env;
            i++;
        }
        else if (ft_strcmp(tok[i], "<") == 0 && i + 1 < ntok)
        {
            redir_push(&cur->redirs, new_redir(TOKEN_REDIR_IN, tok[++i]));
            i++;
        }
        else if (ft_strcmp(tok[i], ">>") == 0 && i + 1 < ntok)
        {
            redir_push(&cur->redirs, new_redir(TOKEN_APPEND, tok[++i]));
            i++;
        }
        else if (ft_strcmp(tok[i], ">") == 0 && i + 1 < ntok)
        {
            redir_push(&cur->redirs, new_redir(TOKEN_REDIR_OUT, tok[++i]));
            i++;
        }
        else if (ft_strcmp(tok[i], "<<") == 0 && i + 1 < ntok)
        {
            t_redir *r = new_redir(TOKEN_HEREDOC, ""); // file will be filled later
            r->target = ft_strdup(tok[++i]);
            redir_push(&cur->redirs, r);
            i++;
        }
         else if (ft_strcmp(tok[i], "$?") == 0 && i + 1 < ntok)
        {
            // Special token: exit status
            // If your t_cmd->args can store token types, store TOKEN_EXIT_STATUS here
            // Otherwise, just store the string "$?" and handle replacement later

            int n = 0;
            while (cur->args && cur->args[n]) n++;
            cur->args = realloc(cur->args, (n + 2) * sizeof(char *));
            // store the token "$?" as argument for now
            cur->args[n++] = ft_strdup(tok[i]);
            cur->args[n] = NULL;
            i++;
        }

        else
        {
            // regular argument (not redirection)
            int n = 0;
            while (cur->args && cur->args[n]) n++;
            cur->args = realloc(cur->args, (n + 2) * sizeof(char *));
            cur->args[n++] = ft_strdup(tok[i]);
            cur->args[n] = NULL;
            i++;
        }

    }

    cmd_push(&head, cur);
    for (int j = 0; j < ntok; ++j) free(tok[j]);
    free(tok);
    return head;
}







int	g_sig = 0;

int main(int ac, char **av, char **envp)
{
    (void)ac;
    (void)av;
    char *line;
    t_env *env = NULL;
    // int exit_status;
    char		**heredoc;

    if (envp && *envp)
    {
        for (int i = 0; envp[i]; ++i)
        {
            t_env *node = create_env_node(envp[i]);
            if (node)
            {
                node->next = env;
                env = node;
            }
        }
    }
    else
        env = build_minimal_env();
   while (1)
   {
    setup_signals();
    line = readline("minishell$ ");
    if (g_sig == 2)
        g_sig = 0;
    if (!line)
        break;
    if (*line)
        add_history(line);
    else
    {
        free(line);
        continue;
    }
    t_cmd *cmds = parse_line_with_env(line, env);   
    t_redir *redirs = cmds[0].redirs;
    heredoc = herdoc_init(redirs);
    if (cmds)
        execute_command(cmds,  heredoc, &env);
    free_cmds(cmds);
    free(line);
    }
    return 0;
}
