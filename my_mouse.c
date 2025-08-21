#include "./include/struct_func.h"

void convert_map(map_size *sz, m_map **mm)
{
    for (int i = 0; i < sz->height; i++)
        for (int j = 0; j < sz->width; j++)
        {
            (*mm)->imap[0][(*mm)->start] = 1;
            (*mm)->imap[sz->height-1][(*mm)->end] = -2;
            if((*mm)->mmap[i][j] == ' ') 
                (*mm)->imap[i][j] = 0;    
            else if((*mm)->mmap[i][j] == '*')
                 (*mm)->imap[i][j] = -3;
        }
} 


void check_for_step(m_map**mm, int i, int j, int step)
{   
    
    int**map = (*mm)->imap;
    if(!map[i+1][j] || map[i+1][j] == -2) map[i+1][j] = step+1;
    if(!map[i-1][j]) map[i-1][j] = step+1;
    if(!map[i][j-1]) map[i][j-1] = step+1;
    if(!map[i][j+1]) map[i][j+1] = step+1;
}

void check_for_path(m_map**mm, int*i, int*j, int step)
{
    int**map = (*mm)->imap;
    if(map[(*i)+1][(*j)] == (step-1)) 
    {   
        *i = (*i)+1;
    }
    if(map[*i-1][*j]== (step-1))
    {
        *i = *i-1;
    } 
    if(map[*i][*j-1]== (step-1))
    {
        *j = *j-1;
    } 
    if(map[*i][*j+1]== (step-1)) 
    {
        *j = *j + 1;
    }
}

void drawing_map(map_size* sz, m_map**mm, int step)
{
    answer*end = (answer*)malloc(sizeof(answer));
    end->i = sz->height-2;
    end->j = (*mm)->end;

    while(step>1)
    {
        (*mm)->mmap[end->i][end->j] = 'o';
        check_for_path(mm, &(end->i), &(end->j), step); 
        step--;
    }
    free(end);
}


void shortest_path(map_size*sz, m_map*mm)
{
    mm->imap[1][mm->start] = 2;
    int step = 2;
    while(mm->imap[sz->height-1][mm->end]==-2)
    {
        for(int i=1; i<sz->height; i++)
        {
            for(int j=1; j<sz->width; j++)
            {
                if(mm->imap[i][j]==step)
                    check_for_step(&mm, i, j, step);
            }
        }  
        step++;  
    }
    sz->steps = step;
    drawing_map(sz, &mm, step);
}

int main(int argc, char **argv)
{
    if (argc > 1)
    {
        if (check_file(argv[1]))
        {
            int fd = open(argv[1], O_RDONLY);
            map_size *sz = (map_size *)malloc(sizeof(map_size));

            if (get_size(fd, sz))
            {
                free(sz);
                return 1;
            }
            m_map *arr = NULL;
            init_map(sz, &arr);
            read_map(fd, sz, arr);
            if (find_start_end(sz, arr))
            {
                write(2, "MAP ERROR", 9);
                _free(sz, arr);
                return 1;
            }
            convert_map(sz, &arr);
            shortest_path(sz, arr);
            print_map(sz, arr);
            _free(sz, arr);
        }
    }
    return 0;
}
