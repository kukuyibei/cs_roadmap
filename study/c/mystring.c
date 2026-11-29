#include <stdio.h>
#include <stddef.h>
#include <assert.h>
size_t my_strlen(const char *s)
{
    assert(s != NULL);
    const char *p = s;
    while (*p != '\0')
        p++;
    return (size_t)(p - s);
}

char *my_strcpy(char *dst, const char *src)
{
    assert(dst != NULL && src != NULL);
    char *d = dst;
    while ((*d++ = *src++) != '\0')
    {
    }
    return dst;
}
char *my_strcat(char *dst, const char *src)
{
    assert(dst != NULL && src != NULL);
    char *d = dst;
    while (*d != '\0')
        d++;
    while ((*d++ = *src++) != '\0')
    {
    }
    return dst;
}
int my_strcmp(const char *a, const char *b)
{
    assert(a != NULL && b != NULL);
    const unsigned char *pa = (const unsigned char *)a;
    const unsigned char *pb = (const unsigned char *)b;
    while (*pa != '\0' && *pa == *pb)
    {
        pa++;
        pb++;
    }
    return (int)*pa - (int)*pb;
}
int main(void)
{
    char buf[32];

    assert(my_strlen("") == 0);
    assert(my_strlen("hello") == 5);

    my_strcpy(buf, "abc");
    assert(my_strcmp(buf, "abc") == 0);

    my_strcat(buf, "def");
    assert(my_strcmp(buf, "abcdef") == 0);
    assert(my_strcmp(buf, "abd") < 0); // 符号对就行
    assert(my_strcmp(buf, "abb") > 0);

    printf("全部通过\n");
    return 0;
}