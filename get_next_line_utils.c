#include "get_next_line.h"

size_t ft_strlen(const char *s)
{
    size_t i;

    i = 0;
    while(s[i]!='\0')
    {
        i++;
    }
    return (i);
}

char *ft_strchr(const char *s, int c)
{
    size_t i;

    i = 0;
    while (s[i] != '\0')
    {
        if(s[i] == c)
            return ((char *)&s[i]);
        i++;
    }
    return (NULL);
}

char *ft_strjoin(char *s1, char *s2) // çok uzun !!!
{
    size_t len;
    char *new_string;
    size_t i;
    size_t j;
    int s1_flag;
    
    s1_flag = 0;
    i = 0;
    j = 0;
    if(s1 == NULL)
    {
        s1 = malloc(1);
        if (!s1)
            return (NULL);
        s1[0] = '\0';
        s1_flag = 1;
    }
    len = ft_strlen(s1) + ft_strlen(s2) + 1;
    new_string = malloc(len);
    if(!new_string && !s1_flag)
        return (NULL);
    else if(!new_string && s1_flag)
    {
        free(s1);
        return (NULL);
    }
    while (s1[i])
    {
        new_string[i] = s1[i];
        i++;
    }
    while (s2[j])
    {
        new_string[i] = s2[j];
        i++;
        j++;
    }
    new_string[i] = '\0';
    if(s1_flag)
        free(s1);
    return (new_string);
}

char *ft_substr(const char *s, size_t start, size_t len)
{
    char *sub;
    size_t i;

    i = 0;

    if(ft_strlen(s) <= start)
        return (NULL);

    sub = malloc(len + 1);
    if(!sub)
        return (NULL);
    while (i < len && s[start + i] != '\0')
    {
        sub[i] = s[start + i];
        i++;
    }
    sub[i] = '\0';
    return (sub);
}

