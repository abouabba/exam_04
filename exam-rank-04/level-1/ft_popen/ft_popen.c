/*
 * EJERCICIO: FT_POPEN
 * 
 * DESCRIPCIÓN:
 * Implementar una versión simplificada de popen() que ejecute comandos
 * y retorne un file descriptor conectado a su entrada o salida.
 * 
 * CONCEPTOS CLAVE:
 * 1. PIPES: Comunicación entre procesos
 * 2. FORK: Crear proceso hijo
 * 3. EXEC: Reemplazar imagen del proceso
 * 4. DUP2: Redirigir file descriptors
 * 5. FILE DESCRIPTORS: Gestión de descriptores de archivo
 * 
 * ALGORITMO:
 * 1. Crear pipe para comunicación
 * 2. Fork para crear proceso hijo
 * 3. En hijo: redirigir stdin/stdout y ejecutar comando
 * 4. En padre: retornar extremo apropiado del pipe
 */

#include <unistd.h>
#include <stdlib.h>
# include "header.h"

int ft_popen(const char *file, char *const argv[], char type)
{
    int fds[2];
    pid_t pid;

    if (!file || !argv || (type != 'r' && type != 'w'))
        return -1;
    if (pipe(fds) == -1)
        return -1;
    pid = fork();
    if (pid == -1)
    {
        close(fds[0]);
        close(fds[1]);
        return -1;
    }
    if (pid == 0)
    {
        if (type == 'r')
        {
            if (dup2(fds[1], STDOUT_FILENO) == -1)
                exit(1);
        }
        else
        {
            if (dup2(fds[0], STDIN_FILENO) == -1)
                exit(1);
        }
        close(fds[0]);
        close(fds[1]);
        execvp(file, argv);
        exit(1);
    }
    if (type == 'r')
    {
        close(fds[1]);
        return fds[0];
    }
    else
    {
        close(fds[0]);
        return fds[1];
    }
}

void	ft_putstr(char *s)
{
	int	i;

	i = 0;
	while (s[i])
	{
		write(1, &s[i], 1);
		i++;
	}
}

char	*check_read(int fd, char *buffer)
{
	char			*temp;
	ssize_t			read_bytes;

	if (BUFFER_SIZE > INT_MAX)
		return (NULL);
	temp = malloc((size_t)BUFFER_SIZE + 1);
	if (!temp)
		return (NULL);
	while (1)
	{
		read_bytes = read(fd, temp, BUFFER_SIZE);
		if (read_bytes <= 0)   
			break ;
		temp[read_bytes] = '\0';
		buffer = ft_strjoin(buffer, temp);
		if (!buffer)
			break ;
		if (ft_strchr(buffer, '\n'))
			break ;
	}
	free(temp);
	return (buffer);
}

char	*get_next(char *buffer)
{
	char	*new_buffer;
	int		i;

	i = 0;
	while (buffer[i])
	{
		if (buffer[i] == '\n')
			break ;
		i++;
	}
	if (!buffer[i])
		return (free(buffer), NULL);
	new_buffer = ft_strdup(buffer + i + 1);
	free(buffer);
	buffer = NULL;
	return (new_buffer);
}

char	*get_the_line(char *buffer)
{
	char	*retu;
	int		i;
	int		j;

	i = 0;
	j = 0;
	while (buffer[i] && (buffer[i] != '\n'))
		i++;
	retu = malloc(i + 2);
	if (!retu)
		return (NULL);
	while (j < i)
	{
		retu[j] = buffer[j];
		j++;
	}
	if (buffer[i] == '\n')
		retu[i++] = '\n';
	retu[i] = '\0';
	return (retu);
}

char	*get_next_line(int fd)
{
	static char	*buffer;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0 || read(fd, NULL, 0) < 0)
		return (free(buffer), buffer = NULL, NULL);
	buffer = check_read(fd, buffer);
	if (!buffer || buffer[0] == '\0')
		return (free(buffer), buffer = NULL, NULL);
	line = get_the_line(buffer);
	buffer = get_next(buffer);
	return (line);
}

size_t	ft_strlen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(char *s1)
{
	size_t	i;
	char	*s2;

	i = 0;
	s2 = malloc((ft_strlen(s1) + 1) * (sizeof(char)));
	if (!s2)
		return (NULL);
	while (s1[i])
	{
		s2[i] = s1[i];
		i++;
	}
	s2[i] = '\0';
	return (s2);
}

char	*ft_strchr(char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)s + i);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)s + i);
	return (NULL);
}

char	*ft_strjoin(char *s1, char *s2)
{
	int		i;
	int		j;
	char	*s_everyone;

	i = 0;
	j = 0;
	if (!s1)
		return (ft_strdup(s2));
	if (!s2)
		return (ft_strdup(s1));
	s_everyone = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!s_everyone)
	{
		free(s1);
		return (NULL);
	}
	while (s1[i])
	{
		s_everyone[i] = s1[i];
		i++;
	}
	while (s2[j])
		s_everyone[i++] = s2[j++];
	s_everyone[i] = '\0';
	return (free(s1), s_everyone);
}


// int main()
// {
//     int  fd;
//     char *line;

//     fd = ft_popen("ls", (char *const []){"ls", NULL}, 'r');
//     while ((line = get_next_line(fd)))
//         ft_putstr(line);
//     return (0);
// }
/*
 * EJEMPLO DE USO:
 * 
 * // Leer output de un comando
 * int main()
 * {
 *     int fd;
 *     char buffer[1024];
 *     ssize_t bytes;
 * 
 *     fd = ft_popen("ls", (char *const []){"ls", "-l", NULL}, 'r');
 *     if (fd == -1)
 *         return 1;
 * 
 *     while ((bytes = read(fd, buffer, sizeof(buffer) - 1)) > 0)
 *     {
 *         buffer[bytes] = '\0';
 *         printf("%s", buffer);
 *     }
 * 
 *     close(fd);
 *     return 0;
 * }
 * 
 * // Escribir input a un comando
 * int main()
 * {
 *     int fd;
 *     
 *     fd = ft_popen("wc", (char *const []){"wc", "-l", NULL}, 'w');
 *     if (fd == -1)
 *         return 1;
 * 
 *     write(fd, "line 1\n", 7);
 *     write(fd, "line 2\n", 7);
 *     write(fd, "line 3\n", 7);
 * 
 *     close(fd);  // wc mostrará "3"
 *     return 0;
 * }
 */

/*
 * DIAGRAMA DE COMUNICACIÓN:
 * 
 * TIPO 'r' (leer del comando):
 * 
 * PADRE                    PIPE                    HIJO
 * ------                  ------                  ------
 *                     fds[0] ←------ fds[1]
 * read(fd) ←----------- |              | ←------ stdout
 *                      |              |         (comando)
 * fd = fds[0]          |              |
 * close(fds[1])        |              |         close(fds[0])
 *                      |              |         close(fds[1])
 *                      |              |         dup2(fds[1], STDOUT)
 * 
 * TIPO 'w' (escribir al comando):
 * 
 * PADRE                    PIPE                    HIJO  
 * ------                  ------                  ------
 *                     fds[0] ------→ fds[1]
 * write(fd) ----------→ |              | ------→ stdin
 *                      |              |         (comando)
 * fd = fds[1]          |              |
 * close(fds[0])        |              |         close(fds[0])
 *                      |              |         close(fds[1])
 *                      |              |         dup2(fds[0], STDIN)
 */

/*
 * GESTIÓN DE ERRORES Y RECURSOS:
 * 
 * 1. VALIDACIÓN DE PARÁMETROS:
 *    - Verificar que file y argv no sean NULL
 *    - Verificar que type sea 'r' o 'w'
 * 
 * 2. MANEJO DE ERRORES DE SISTEMA:
 *    - pipe() puede fallar (no hay descriptores disponibles)
 *    - fork() puede fallar (no hay memoria/procesos)
 *    - dup2() puede fallar (descriptor inválido)
 *    - execvp() puede fallar (comando no encontrado)
 * 
 * 3. GESTIÓN DE FILE DESCRIPTORS:
 *    - CRUCIAL cerrar descriptores no necesarios
 *    - Evitar leaks de descriptores
 *    - Cerrar en orden correcto para evitar deadlocks
 * 
 * 4. PROCESOS ZOMBIE:
 *    - Esta implementación no maneja wait()
 *    - En implementación completa, necesitaríamos ft_pclose()
 *    - Almacenar PIDs para hacer wait() posteriormente
 */

/*
 * DIFERENCIAS CON POPEN() ESTÁNDAR:
 * 
 * 1. INTERFACE SIMPLIFICADA:
 *    - popen() usa string de comando, ft_popen() usa argv[]
 *    - popen() retorna FILE*, ft_popen() retorna int (fd)
 * 
 * 2. SIN SHELL:
 *    - popen() ejecuta comando a través de /bin/sh
 *    - ft_popen() ejecuta directamente con execvp()
 *    - Más seguro (no injection), pero menos flexible
 * 
 * 3. SIN CLEANUP AUTOMÁTICO:
 *    - popen() se empareja con pclose()
 *    - ft_popen() requiere close() manual del fd
 *    - No maneja automáticamente procesos zombie
 */

/*
 * PUNTOS CLAVE PARA EL EXAMEN:
 * 
 * 1. CONCEPTO DE PIPE:
 *    - Comunicación unidireccional entre procesos
 *    - write end → read end
 *    - pipe() crea ambos extremos
 * 
 * 2. REDIRECCIÓN CON DUP2:
 *    - dup2(oldfd, newfd) hace que newfd sea copia de oldfd
 *    - dup2(pipe_fd, STDOUT_FILENO) redirige stdout al pipe
 *    - Fundamental para conectar comando con pipe
 * 
 * 3. GESTIÓN DE DESCRIPTORES:
 *    - Cerrar descriptores no necesarios
 *    - Cada extremo del pipe debe cerrarse en el proceso correcto
 *    - Leaks de descriptores pueden causar deadlocks
 * 
 * 4. EXECVP vs EXEC FAMILY:
 *    - execvp() busca en PATH automáticamente
 *    - Usa array de argumentos (más seguro que system())
 *    - Reemplaza completamente la imagen del proceso
 * 
 * 5. TIPOS DE COMUNICACIÓN:
 *    - 'r': padre lee, hijo escribe (stdout del hijo → pipe → padre)
 *    - 'w': padre escribe, hijo lee (padre → pipe → stdin del hijo)
 *    - Entender la dirección del flujo de datos es crucial
 */