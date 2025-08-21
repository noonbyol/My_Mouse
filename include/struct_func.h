#ifndef MY_STRUCT_H
#define MY_STRUCT_H

#include "structs.h"
#include "string_func.h"

int get_size(int fd, map_size *sz);
void init_map(map_size *sz, m_map **mm);
void read_map(int fd, map_size *sz, m_map *arr);
int find_start_end(map_size *sz, m_map *mm);
void print_map(map_size *sz, m_map *arr);
void _free(map_size *sz, m_map *mm);

#endif
