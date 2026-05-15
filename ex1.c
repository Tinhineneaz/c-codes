#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
int arr[9][9] = {
    {5,3,4,6,7,8,9,1,2},
    {6,7,2,1,9,5,3,4,8},
    {1,9,8,3,4,2,5,6,7},
    {8,5,9,7,6,1,4,2,3},
    {4,2,6,8,5,3,7,9,1},
    {7,1,3,9,2,4,8,5,6},
    {9,6,1,5,3,7,2,8,4},
    {2,8,7,4,1,9,6,3,5},
    {3,4,5,2,8,6,1,7,9}
};
int results[11]={0};
typedef struct {
    int row;
    int column;
    int index;
} parameters;
parameters subgrid_params[9];
void *subgrid(void*param){
    parameters *data=(parameters*)param;
    int val;
    for(int i=data->row;i<data->row+3;i++){
        int seen[10]={0};
        for(int j=data->column;j<data->column+3;j++){
            val=arr[i][j];
            if(val>=1 && val<=9){
                if(seen[val]!=1)
                    seen[val]=1;
                else
                    return NULL;
            }else
                return NULL;
        }
    }
    results[data->index+2]=1;
    return NULL;
}
void *rows(void *param){
    int val;
    for(int i=0;i<9;i++){
        int seen[10]={0};
        for(int j=0;j<9;j++){
            val=arr[i][j];
            if(val>=1 && val<=9){
                if(seen[val]!=1)
                    seen[val]=1;
                else
                    return NULL;
            }else
                return NULL;
        }
    }
    results[0]=1;
    return NULL;
}
void *columns(void *param){
    int val;
    for(int j=0;j<9;j++){
        int seen[10]={0};
        for(int i=0;i<9;i++){
            val=arr[i][j];
            if(val>=1 && val<=9){
                if(seen[val]!=1)
                    seen[val]=1;
                else
                    return NULL;
            }else
                return NULL;
        }
    }
    results[1]=1;
    return NULL;
}


int main(){
    pthread_t t[9],tr,tc;
    int idx=0;
    for(int i=0;i<9;i+=3){
        for(int j=0;j<9;j+=3){
            subgrid_params[idx].row=i;
            subgrid_params[idx].column=j;
            subgrid_params[idx].index=idx;
            pthread_create(&t[idx],NULL,subgrid,&subgrid_params[idx]);
            idx++;
        }
    }
    pthread_create(&tr,NULL,rows,NULL);
    pthread_create(&tc,NULL,columns,NULL);
    for(int i=0;i<9;i++){
        pthread_join(t[i],NULL);
    }
    pthread_join(tr,NULL);
    pthread_join(tc,NULL);
    int valid=1;
    for(int i=0;i<11;i++)
        if(results[i]==0){
            valid=0;break;
        }
    printf("Sodoku solution is %s\n", valid?"Valid":"Invalid");
    return 0;
}