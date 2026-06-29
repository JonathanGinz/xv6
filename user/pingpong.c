#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int parent_to_child_pipe[2];
    int child_to_parent_pipe[2];
    char current_data[5];
    pipe(child_to_parent_pipe);
    pipe(parent_to_child_pipe);
    // its a child
    if (fork() == 0)
    {
        // close the irrelavent pipes
        close(parent_to_child_pipe[1]);
        close(child_to_parent_pipe[0]);
        write(child_to_parent_pipe[1], "pong", 4);
        read(parent_to_child_pipe[0], &current_data, 5);
        printf("%d: received %s\n", getpid(), current_data);
        close(parent_to_child_pipe[0]);
        close(child_to_parent_pipe[1]);
    }
    else
    {
        // close the irrelavent pipes
        close(child_to_parent_pipe[1]);
        close(parent_to_child_pipe[0]);
        write(parent_to_child_pipe[1], "ping", 4);
        read(child_to_parent_pipe[0], &current_data, 5);
        // to not break the stdin by printing both at the same time.
        sleep(10);
        printf("%d: received %s\n", getpid(), current_data);
        close(child_to_parent_pipe[0]);
        close(parent_to_child_pipe[1]);
    }
}
