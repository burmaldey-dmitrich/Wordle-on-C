#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>

signed main(){
    char buf[16]; // word len 

    printf("Введите длину вашего слова: ");

    if(fgets(buf, sizeof(buf), stdin) == NULL){
        printf("Don't try to pwn me");
        return 1;
    }

    errno = 0;
    char* end = NULL;
    long len = strtol(buf, &end, 10);

    if(len < 0 || len > INT_MAX || errno == ERANGE || (*end != '\n' && *end != '\0') || end == buf){
        printf("NAGLIY HACKER!!!\nALERT!!!\nALERT!!!");
    }



}