#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main()
{
    printf("[ID = %d] I am the root parent\n", getpid());

    int r = fork();

    if (r == 0)   // First child
    {
        printf("[ID = %d] My parent is [%d]\n", getpid(), getppid());

        r = fork();   // Grandchild of first child

        if (r == 0)
        {
            printf("[ID = %d] My parent is [%d]\n", getpid(), getppid());
        }else{
        wait(NULL);   // Wait for its own child

        }   // Wait for its own child
    }
    else
    {
        r = fork();

        if (r == 0)   // Second child
        {
            printf("[ID = %d] My parent is [%d]\n", getpid(), getppid());

            r = fork();   // Grandchild of second child

            if (r == 0)
            {
                printf("[ID = %d] My parent is [%d]\n", getpid(), getppid());
            }else{

            wait(NULL);}   // Wait for its own child
        }
        else
        {
            wait(NULL);
            wait(NULL);
        }
    }

    return 0;
}
