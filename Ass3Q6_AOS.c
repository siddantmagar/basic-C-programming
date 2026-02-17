#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>

void listFiles(char* path, char* str) {
  DIR *dr = opendir(path);
  if(dr != NULL) {
    struct dirent *de;
    while((de = readdir(dr)) != NULL) 
    {
      char *name = de->d_name;  // Get the name of the file/folder
      if(strstr(name, str)) 
	{ // Check if name starts with the given string
	      printf("%s\n",name);  // Yes, print the full path
        }
 }
    closedir(dr);
	}
}

int main(int argc, char* argv[]) {

  if(argc != 2) { 
    printf("Usage: %s foo\n", argv[0]);
    return 1;
  }
listFiles(".", argv[1]);  
// Start listing files from the current directory with the matching string
return 0;
}
