#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
int N1;
int main()
{    
    scanf("%d", &N1);

    int ret = fork();

    if (ret== 0)   // First child
    {   int sum =0;
        for (int i = 0; i <= N1; i++)
            sum += i;

        printf("[ID = %d] The sum of positive integers up to %d is %d\n",
               getpid(),N1,sum);
    }
    else
    {
        ret = fork();

        if (ret == 0)   // Second child
        {
            int fact =1;
        for (int i = 1; i <= N1; i++)
            fact*= i;

        printf("[ID = %d] The factorial of %d is %d\n",
               getpid(),N1,fact);

        }
        else   // Parent
        {
            wait(NULL);
	    wait(NULL);
            printf("[ID = %d] Done\n", getpid());
        }
    }

    return 0;
}
