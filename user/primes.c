#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#define MAX_RESOURCES 10
void child_sieve(int *p)
{
    int prime;
    int p2[2];
    if (read(p[0], &prime, sizeof(int)) == 0)
    {
        close(p[0]);
        return;
    }
    printf("prime %d\n", prime);
    pipe(p2);
    if (fork() == 0)
    {
        close(p2[1]);
        child_sieve(p2);
    }
    else
    {
        close(p2[0]);
        int num;
        // read all of remaining nums, and only write those who r not divisable, just like marking off a number in the sieve! magniv
        while (read(p[0], &num, sizeof(int)) != 0)
        {
            if (num % prime != 0)
            {
                write(p2[1], &num, sizeof(int));
            }
        }
        close(p[0]);
        close(p2[1]);
        wait(0);
    }
}
int main(int argc, char *argv[])
{
    int p[2];
    pipe(p);
    for (int i = 2; i <= 35; ++i)
    {
        write(p[1], &i, sizeof(int));
    }
    close(p[1]);
    if (fork() == 0)
    {
        child_sieve(p);
    }
    else
    {
        close(p[0]);
        wait(0);
    }
}
