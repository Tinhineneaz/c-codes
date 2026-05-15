#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
void * PrintHello(void * data){
pthread_t t_id=(pthread_t)data;
//sleep(1);
// pthread_join(t_id,NULL);
printf("\n Hello from new thread %u - got %d !\n",pthread_self(), data);
pthread_exit(NULL);
}
int main(){
int rc;
pthread_t thread_id;
pthread_t t_id;
t_id=pthread_self();
rc = pthread_create(&thread_id, NULL, PrintHello, (void*)t_id);
if(rc)
{
printf("\n ERROR: return code from pthread_create is %d \n", rc);
exit(1);
}
// pthread_join(thread_id,NULL);
printf("\n I am thread %u.Created new thread (%u)... \n",t_id, thread_id);
pthread_join(thread_id,NULL);
}