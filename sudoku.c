#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

char **read_txt(char *str)
{
    char **map;
    int i;
    int fd;

    fd = open(str, O_RDONLY);
    if (fd < 0)
        return NULL;

    map = malloc(sizeof(char *) * 9);
    if (!map)
        return NULL;

    i = 0;
    while (i < 9)
    {
        map[i] = malloc(10);
        if (!map[i])
            return NULL;
        read(fd, map[i], 9);
        map[i][9] = '\0';
        read(fd, &(char){0}, 1);
        i++;
    }
    close(fd);
    return map;
}


void print_map(char **map)
{
    int i = 0;
    int j;
    while (i < 9)
    {
        j = 0;
        while(j < 9)
        {
            printf("%c ", map[i][j]);
            j++;
        }
        printf("\n");
        i++;
    }
}


int find_empty(char **map, int *row, int *col)
{
    *row = 0;
    while (*row < 9)
    {
        *col = 0;
        while (*col < 9)
        {
            if (map[*row][*col] == '0')
                return 1;
            (*col)++;
        }
        (*row)++;
    }
    return 0;
}


int is_safe(char **map, int row, int col, char n)
{
    int i;
    int j;

    i = 0;
    while (i < 9)
    {
        if (map[row][i] == n || map[i][col] == n)
            return 0;
        i++;
    }

    row -= row % 3;
    col -= col % 3;

    i = 0;
    while (i < 3)
    {
        j = 0;
        while (j < 3)
        {
            if (map[row + i][col + j] == n)
                return 0;
            j++;
        }
        i++;
    }
    return 1;
}


int solve(char **map)
{
    int row;
    int col;
    char n;

    if (!find_empty(map, &row, &col))
        return 1;

    n = '1';
    while (n <= '9')
    {
        if (is_safe(map, row, col, n))
        {
            map[row][col] = n;
            if (solve(map))
                return 1;
            map[row][col] = '0';
        }
        n++;
    }
    return 0;
}


int main(int ac, char **av)
{
    char **map;
    int    i;

    i = 0;
    if (ac != 2)
        return write(1, "Usage: ./sudoku map.txt\n", 24), 1;

    map = read_txt(av[1]);
    if (!map)
        return write(1, "Map read failed\n", 16), 1;

    if (solve(map))
        print_map(map);
    else
        write(1, "No solution\n", 12);
    while (i < 9)
    {
        free(map[i]);
        i++;
    }
    free(map);
    
    return 0;
}
