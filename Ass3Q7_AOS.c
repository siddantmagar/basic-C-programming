#include<string.h>
#include<fcntl.h>
#include<stdlib.h>
#include<stdio.h>
#include<dirent.h>

int main(void)
{
    DIR *d;
    struct dirent *dir;
    char x[25];
    d = opendir(".");
    if (d)
    {
        while ((dir = readdir(d)) != NULL)
        {
            printf("%s\n", dir->d_name);
        }
bzero(x,sizeof(x));
strcat(x,"ls .");
strcat(x,"|");
strcat(x," wc -l");
system(x);                
        closedir(d);
    }
    return(0);
}
