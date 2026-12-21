#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdbool.h>
#include <string.h>

void clear(char *s) // clearing input
{
    if(strchr(s, '\n') == NULL)
    {
        int c;
        while((c = getchar()) != '\n' && c != EOF);
    }
    s[strcspn(s, "\r\n")] = '\0';
}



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
    clear(buf);
    errno = 0;
    char* end = NULL;
    int len = strtol(buf, &end, 10);

    if(len <= 0 || len > 1000 || errno == ERANGE || (*end != '\0') || end == buf)
    {
        printf("NAGLIY HACKER!!!\nALERT!!!\nALERT!!!");
        return 1;
    }

    char world[len + 1];
    memset(world, 0, sizeof(world));
    printf("Длина: %d\nВведие ваше слово: ", len);
    
    if(fgets(world, len + 1, stdin) == NULL)
    {
        printf("STOP HACK ME");
        return 1;
    }
    clear(world);
    while (check)
    {
        check = false;
        printf("Попытка №%d ", attempts);
        char try[len + 1];
        memset(try, 0, sizeof(try));
         
        if(fgets(try, len + 1, stdin) == NULL)
        {
            puts("Не могу прочитать");
            check = true;
            continue;
        }
        clear(try);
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