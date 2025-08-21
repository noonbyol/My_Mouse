#include "../include/struct_func.h"

int get_size(int fd, map_size *sz)
{
    sz->height = 0;
    sz->width = 0;
    sz->steps=0;
    char *num = (char *)calloc(4, sizeof(char));
    char c;
    int m = 0, flag = 0;
    while (read(fd, &c, 1) > 0)
    {
        if (flag == 0)
        {
            if (check_num(c))
            {
                write(2, "MAP ERROR", 9);
                return 1;
            }
            num[m] = c;
        }
        if (c == 'x')
        {
            num[m] = '\0';
            sz->height = my_atoi(num);
            making_null(num, m);
            m = 0;
            continue;
        }
        else if (c == '*')
        {
            num[m] = '\0';
            sz->width = my_atoi(num);
            flag = 1;
            continue;
        }
        else if (c == '\n')
            break;
        m++;
    }
    free(num);
    return 0;
}

void init_map(map_size *sz, m_map **mm)
{
    *mm = (m_map *)malloc(sizeof(m_map));
    (*mm)->mmap = (char**)calloc(sz->height, sizeof(char*));
    (*mm)->imap = (int**)calloc(sz->height, sizeof(int*));
    (*mm)->start = 0;
    (*mm)->end = 0;

    for (int i = 0; i < sz->height; i++)
    {
        (*mm)->imap[i] = (int*)calloc(sz->width, sizeof(int));
        (*mm)->mmap[i] = (char*)calloc(sz->width + 1, sizeof(char));
    }
}

void read_map(int fd, map_size *sz, m_map *arr)
{
    char c;
    for (int i = 0; i < sz->height; i++)
    {
        read(fd, arr->mmap[i], sz->width);
        read(fd, &c, 1);
    }
    close(fd);
}


int find_start_end(map_size *sz, m_map *mm)
{
    int s_flag = 0, e_flag = 0;
    for (int j = 0; j < sz->width; j++)
    {
        if (mm->mmap[0][j] == '1')
        {
            s_flag = 1;
            mm->start = j;
        }
        if (mm->mmap[sz->height - 1][j] == '2')
        {
            e_flag = 1;
            mm->end = j;
        }
    }
    if (s_flag && e_flag)
        return 0;
    return 1;
}

void print_map(map_size *sz, m_map *arr)
{
    printf("%dx%d* o12\n", sz->height, sz->width);
    for (int i = 0; i < sz->height; i++)
        printf("%s\n", arr->mmap[i]);
    printf("%d STEPS\n", sz->steps-2);
}


void _free(map_size *sz, m_map *mm)
{
    for (int i = 0; i < sz->height; i++)
    {
        free(mm->mmap[i]);
        free(mm->imap[i]);
    }
    free(mm->mmap);
    free(mm->imap);
    free(mm);
    free(sz);
}

