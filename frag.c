#include <stdio.h>
#include <stdlib.h>

void first_fit(arg1,arg2){
    for(int i=0;i<4;i++){
        for(int j=0;j<5;j++){
            if(mem[j]>pro[i]){
                mem[j]=-pro[i];
            }
        }
    }
    int frag=0;
    for(int i=0;i<5;i++){
        frag+=mem[i];
    }
    print("first fit frag is:%d\n",frag);
}
void best_fit(arg1,arg2){
    int max=100;
    int min=600;
    for(int i=0;i<4;i++){
        for(int j=0;j<5;j++){
            if(mem[j]>pro[i]&& mem[j]<mem[min]){
                min=j;
            }
        }
        mem[min]=-pro[i];

    }
    int frag=0;
    for(int i=0;i<5;i++){
        frag+=mem[i];
    }
    print("best fit frag is:%d\n",frag);
}
void worst_fit(arg1,arg2){
    int max=100;
    int min=600;
    for(int i=0;i<4;i++){
        for(int j=0;j<5;j++){
            if(mem[j]>pro[i]&& mem[j]<mem[max]){
                max=j;
            }
        }
        mem[max]=-pro[i];

    }
    int frag=0;
    for(int i=0;i<5;i++){
        frag+=mem[i];
    }
    print("worst fit frag is:%d\n",frag);
}
int main(){
    int mem[5]={100,500,200,300,600};
    int pro[4]={212,417,112,426};
    first_fit(pro[4],mem[5]);
    best_fit(pro[4],mem[5]);
    worst_fit(pro[4],mem[5]);
}