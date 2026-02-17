#include<stdio.h> 
#include<unistd.h> 
#include<dirent.h> 
#include<string.h> 
#include<time.h> 
#include<stdlib.h> 
#include<sys/stat.h> 
#include<sys/types.h>

int main(int argc,char* argv[])
{
struct stat info; 
/*dev_t       st_dev;     /* ID of device containing file */
     ino_t       st_ino;     /* inode number */
     mode_t      st_mode;    /* protection */
     nlink_t     st_nlink;   /* number of hard links */
     uid_t       st_uid;     /* user ID of owner */
     gid_t       st_gid;     /* group ID of owner */
     dev_t       st_rdev;    /* device ID (if special file) */
     off_t       st_size;    /* total size, in bytes */
     time_t      st_atime;   /* time of last access */
     time_t      st_mtime;   /* time of last modification */
     time_t      st_ctime;   /* time of last status change */
     blksize_t   st_blksize; /* blocksize for filesystem I/O */
     blkcnt_t    st_blocks;  /* number of blocks allocated */
*/
if(argc!=2)
{
printf("Enter a filename"); scanf("%s",argv[1]);
}
if(stat(argv[1],&info)==-1)
{
printf("stat error/n"); exit(0);
}
printf("inode number=%d\n",info.st_ino); 
printf("size = %d",(long)info.st_size);
printf("last file access = %s\n",ctime(&info.st_atime)); 
printf("notification time = %s\n",ctime(&info.st_mtime)); 
printf("No of Hardlink = %d\n",info.st_nlink); 
printf("File Permissions : \n");
printf((info.st_mode && S_IRUSR)?"r":"-");
printf((info.st_mode && S_IWUSR)?"w":"-");
printf((info.st_mode && S_IXUSR)?"x":"-");
return 0;
}

