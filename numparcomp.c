#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
pthread_mutex_t lock;
typedef struct
{
double
*a;
double
*b;
double
sum;
int
veclen;
} DOTDATA;
#define VECLEN 100
DOTDATA dotstr;
void *dotprod(void *arg)
{
    int id=*((int*)arg);
int start, end, i;
double mysum, *x, *y;
start=id*(dotstr.veclen/4);
end = (dotstr.veclen/4)+start;
x = dotstr.a;
y = dotstr.b;
mysum = 0;
for (i=start; i<end ; i++)
{
mysum += (x[i] * y[i]);
}
pthread_mutex_lock(&lock);
dotstr.sum+=mysum;
pthread_mutex_unlock(&lock);
return NULL;
}
int main (int argc, char *argv[])
{
int i,len;
double *a, *b;
len = VECLEN;
a = (double*) malloc (len*sizeof(double));
b = (double*) malloc (len*sizeof(double));
for (i=0; i<len; i++) {
a[i]=1;
b[i]=a[i];
}
dotstr.veclen = len;
dotstr.a = a;
dotstr.b = b;
dotstr.sum=0;
pthread_t t[4];
int ids[4];
if(pthread_mutex_init(&lock, NULL)!=0){
    printf("\n Mutex init failed\n");
    return 1;
}
int st=0;
for(int j=0;j<4;j++){
    ids[j]=j;
    pthread_create(&t[j],NULL,&dotprod,&ids[j]);
}
for(int j=0;j<4;j++){
    pthread_join(t[j],NULL);
}
printf ("Sum = %f \n", dotstr.sum);
free (a);
free (b);
pthread_mutex_destroy(&lock);
return 0;
}