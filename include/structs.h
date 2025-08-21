#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <malloc.h>
#include <limits.h>
#include <stdbool.h>

typedef struct
{
    int i;
    int j;
} answer;

typedef struct
{
    int height;
    int width;
    int steps;
} map_size;


typedef struct
{
    int start;
    int end;
    int**imap;
    char **mmap;
} m_map;

#endif