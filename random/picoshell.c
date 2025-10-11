#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int picoshell(char **cmds[])
{
    int count = 0;
    int prev_read_fd = -1;  // Le fd de lecture du pipe précédent (initialement aucun)
    int pipe_fd[2];         // Le pipe courant [0]=lecture, [1]=écriture
    pid_t pid;
    int i;

    // Compter le nombre total de commandes
    while (cmds[count])
        count++;
    if (count == 0)
        return (1);

    for (i = 0; i < count; i++)
    {
        // Sauvegarder le fd de lecture pour cette commande
        int current_read_fd = prev_read_fd;
        int current_write_fd = -1;

        // Créer un nouveau pipe SEULEMENT s'il y a une commande suivante
        // (la dernière commande n'a pas besoin de pipe de sortie)
        if (i < count - 1)
        {
            if (pipe(pipe_fd) == -1)
            {
                // En cas d'erreur, fermer le fd précédent s'il existe
                if (current_read_fd != -1)
                    close(current_read_fd);
                return (1);
            }
            current_write_fd = pipe_fd[1];  // Cette commande écrit ici
            prev_read_fd = pipe_fd[0];      // La PROCHAINE commande lira ici
        }

        pid = fork();
        if (pid == -1)
        {
            // Nettoyer en cas d'erreur de fork
            if (current_read_fd != -1)
                close(current_read_fd);
            if (current_write_fd != -1)
            {
                close(current_write_fd);
                close(pipe_fd[0]);
            }
            return (1);
        }

        if (pid == 0)  // Processus enfant
        {
            // Si ce n'est pas la première commande, rediriger stdin
            // depuis le pipe précédent
            if (current_read_fd != -1)
            {
                dup2(current_read_fd, STDIN_FILENO);
                close(current_read_fd);  // Plus besoin du fd original
            }
            
            // Si ce n'est pas la dernière commande, rediriger stdout
            // vers le pipe courant
            if (current_write_fd != -1)
            {
                dup2(current_write_fd, STDOUT_FILENO);
                close(current_write_fd);    // Plus besoin du fd d'écriture
                close(pipe_fd[0]);          // Plus besoin du fd de lecture
            }

            // Exécuter la commande
            execvp(cmds[i][0], cmds[i]);
            exit(1);  // Si execvp échoue
        }
        else  // Processus parent
        {
            // Fermer immédiatement les fd que le parent n'utilise plus
            
            // Le fd de lecture précédent n'est plus nécessaire
            // (l'enfant l'a copié avec dup2)
            if (current_read_fd != -1)
                close(current_read_fd);
            
            // Le fd d'écriture du pipe courant n'est plus nécessaire
            // (l'enfant l'a copié avec dup2)
            if (current_write_fd != -1)
                close(current_write_fd);
            
            // Attendre que cette commande se termine
            wait(NULL);
        }
    }

    return (0);
}