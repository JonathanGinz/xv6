#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"
int main(int argc, char *argv[])
{
    char *new_args[MAXARG];
    int i = 0;
    for (; argv[i + 1] != 0; i++)
    {
        new_args[i] = argv[i + 1];
    }
    char buff[MAXPATH];
    // gets reads from stdin
    while (gets(buff, sizeof(buff)) && strlen(buff) != 0)
    {
        // rm newline
        buff[strlen(buff) - 1] = '\0';
        new_args[i] = buff;

        if (fork() == 0)
        {
            exec(new_args[0], new_args);
            exit(0);
        }
        else
        {
            wait(0);
        }
    }

    exit(0);
}
