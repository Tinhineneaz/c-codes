#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
int tot_items = 0 ;
struct kidrec {
int data ;
pthread_t id ;
} ;
#define NKIDS 50
#define NLOOPS 100000
void *kidfunc(void *p)
{
int *ip = (int *)p ;
int tmp, n ;
tmp = tot_items ;
for (n=0; n<NLOOPS; ++n) tot_items = tmp + *ip ;
pthread_exit(NULL);
}
main ( ){
struct kidrec kids[NKIDS] ;
int m ;
for (m=0; m<NKIDS; ++m)
{
kids[m].data = m+1 ;
pthread_create (&kids[m].id, NULL, kidfunc, &kids[m].data) ;
//pthread_join (kids[m].id, NULL) ;
}
for (m=0; m<NKIDS; ++m) pthread_join (kids[m].id, NULL) ;printf ("End of Program. Grand Total = %d\n", tot_items) ;
pthread_exit(NULL);
}