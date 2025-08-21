
void making_null(char *s, int n)
{
    for (int i = 0; i < n; i++)
        s[i] = '\0';
}

int _strcmp(char *s1, char *s2)
{
    int i;
    for (i = 0; s1[i] != '\0' && s2[i] != '\0'; i++)
        if (s1[i] != s2[i])
            return s1[i] - s2[i];
    return s1[i] - s2[i];
}


int my_atoi(char *param_1)
{
    int m, value = 0;

    for (int i = 0; i < param_1[i]; i++)
    {
        if (param_1[i] != '-')
        {
            m = param_1[i] - '0';
            value = 10 * value + m;
        }
    }
    if (param_1[0] == '-')
        value *= -1;

    return value;
}

int check_file(char *file)
{
    for (int i = 0; file[i]; i++)
    {
        while (file[i] != '.')
            i++;
        if (!_strcmp(&file[i + 1], "map"))
            return 1;
    }
    return 0;
}

int check_num(char c)
{
    if (c < '0' && c > '9')
        return 1;
    return 0;
}

