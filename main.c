#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>

signed main()
{
    char buf[16]; // word len 
    int attempts = 1;
    bool check = true;


    printf("Введите длину вашего слова: ");

    if(fgets(buf, sizeof(buf), stdin) == NULL)
    {
        printf("Don't try to pwn me");
        return 1;
    }

    errno = 0;
    char* end = NULL;
    int len = strtol(buf, &end, 10);

    if(len <= 0 || len > 1000 || errno == ERANGE || (*end != '\n' && *end != '\0') || end == buf)
    {
        printf("NAGLIY HACKER!!!\nALERT!!!\nALERT!!!");
        return 1;
    }

    char world[len + 1];
    printf("Длина: %lu\nВведие ваше слово: ", len);
    
    if(fgets(world, len + 1, stdin) == NULL)
    {
        printf("STOP HACK ME");
        return 1;
    }

    while (check)
    {
        check = false;
        printf("Попытка №%d ", attempts);
        char try[len + 1];
        if(fgets(try, len + 1, stdin) == NULL)
        {
            puts("Не могу прочитать");
            check = true;
            continue;
        }
        for(size_t i = 0; i < len; i++)
        {
            if(world[i] == try[i]) {
                printf("+");
            } else {
                printf("-");
                check = true;
            }
        }
        puts("");
        attempts++;

    }

    puts("Congratz!!! You are winner");
    return 0;



}