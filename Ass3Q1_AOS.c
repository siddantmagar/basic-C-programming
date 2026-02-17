#include<stdio.h>
#include<unistd.h>
#include<dirent.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include<sys/stat.h>
#include<sys/types.h>
#include <fcntl.h>
 
char    buf1[] = "abcdefghij";
char    buf2[] = "ABCDEFGHIJ";
int main(void)
{
void err_sys(const char* x)
{
    perror(x);
    exit(1);
}
int fd;
 
if ((fd = creat("file.hole", O_RDWR)) < 0)
err_sys("creat error");
if (write(fd, buf1, 10) != 10) err_sys("buf1 write error");
/* offset now = 10 */
if (lseek(fd, 16384, SEEK_SET) == -1) err_sys("lseek error");

/* offset now = 16384 */
if (write(fd, buf2, 10) != 10) err_sys("buf2 write error");
/* offset now = 16394 */
exit(0);
}
