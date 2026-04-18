#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
void printbinary(unsigned int k)
{
    printf("[+] BIN_VIEW > ");
    for (int i = 8; i >= 0; i--) {
        printf("%d", (k >> i) & 1);
    }
    printf("\n");
}
int main()
{
    char* logo[] = {
            "   .--.             \n",
            "  /.-. '----------. \n",
            "  \\'-' .----------'\n",
            "   '--'             \n"
    };
    char *txtPrnt = "\nTool made by KernelPhantom010 (GitHub)";
    char fileExecPth[2560];
    FILE *f;
    int file_Desc = 0;

    for (int init = 0; init < 4; init++)
    {
        printf("%s", logo[init]);
    }
    for (int x = 0; x < strlen(txtPrnt); x++)
    {
        printf("%c", txtPrnt[x]);
    }
    printf("\nProvide file path below\n>  ");
    fgets(fileExecPth, sizeof(fileExecPth), stdin);
    fileExecPth[strcspn(fileExecPth, "\n")] = '\0';
    if (f = fopen(fileExecPth, "r"))
    {
        printf("\n[+] File found! Continue..\n");
        fclose(f);
    }else{
        printf("\n[+] File provided was not found. :c\nMaybe try remove the quotation marks (if not already removed)?\n");
        int errval = errno;
        printf("ERRNO -> %d", errval);
        exit(0);
    }
    struct stat fileStatus_struct = {0};
    //als nächstes fstat nutzen
    file_Desc = open(fileExecPth, O_RDWR);
    if (file_Desc == -1 )
    {
        printf("\n[+] Couldn't get file handle");
        exit(0);
    }
    fstat(file_Desc, &fileStatus_struct);
    mode_t file_perms = (fileStatus_struct.st_mode & S_IRWXU | S_IRWXG | S_IRWXO);
    printf("\n[+]----- OWNER -----[+]\n");
    
    (file_perms & S_IRUSR) ? printf("> O. is allowed to read\n") : printf("> O. is NOT allowed to read\n");
    printbinary(S_IRUSR);
    (file_perms & S_IWUSR) ? printf("> O. is allowed to write\n") : printf("> O. is NOT allowed to write\n");
    printbinary(S_IWUSR);
    (file_perms & S_IXUSR) ? printf("> O. is allowed to execute\n") : printf("> O. is NOT allowed to execute\n");
    printbinary(S_IXUSR);
    
    printf("\n\n[+]----- GROUP -----[+]\n");

    (file_perms & S_IRGRP) ? printf("> Group is allowed to read\n") : printf("> Group is NOT allowed to read\n");
    printbinary(S_IRGRP);
    (file_perms & S_IWGRP) ? printf("> Group is allowed to write\n") : printf("> Group is NOT allowed to write\n");
    printbinary(S_IWGRP);
    (file_perms & S_IXGRP) ? printf("> Group is allowed to execute\n") : printf("> Group is NOT allowed to execute\n");
    printbinary(S_IXGRP);

    printf("\n\n[+]----- Other -----[+]\n");

    (file_perms & S_IROTH) ? printf("> O.U is allowed to read\n") : printf("> O.U is NOT allowed to read\n");
    printbinary(S_IROTH);
    (file_perms & S_IWOTH) ? printf("> O.U is allowed to write\n") : printf("> O.U is NOT allowed to write\n");
    printbinary(S_IWOTH);
    (file_perms & S_IXOTH) ? printf("> O.U is allowed to execute\n") : printf("> O.U is NOT allowed to execute\n");
    printbinary(S_IXOTH);
    printf("\n--------------");
    //for 'other users'

}