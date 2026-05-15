#include <stdio.h>
struct pcb{
    int id;
    int bt;
    int wt;
    int tt;
    int pri;
};
int main(){
    int n;
    printf("Enter the nbr of processes\n");
    scanf("%d",&n);
    struct pcb p[n];
    for(int i=0;i<n;i++){
        p[i].id=i;
        printf("Enter the burst time and the priority of p%d\n",i);
        scanf("%d",&p[i].bt);
        scanf("%d",&p[i].pri);

    }
    int min;
    struct pcb temp;
    for(int i=0;i<n;i++){
        min=i;
        for(int j=i+1;j<n;j++){
            if(p[j].pri<p[min].pri){
                min=j;
            }
            if(p[j].pri==p[min].pri){
                if(p[j].id<p[min].id){
                    min=j;
                }
            }
        }
        temp=p[i];
        p[i]=p[min];
        p[min]=temp;
        
    }
    p[0].wt=0;
    p[0].tt=p[0].bt;
    for(int i=1;i<n;i++){
        p[i].wt=p[i-1].tt;
        p[i].tt=p[i].wt+p[i].bt;
    }
    float avgwt, avgtt;
    int totwt=0,tottt=0;
    for(int i=0;i<n;i++){
        totwt+=p[i].wt;
        tottt+=p[i].tt;
    }
    avgwt=(float)totwt/n;
    avgtt=(float)tottt/n;
    printf("the avgwt=%f\nthe avgtt=%f\n",avgwt,avgtt);
    printf("The Gantt chart:\n");
    
    for(int i=0;i<n;i++){
        printf("%d--p%d--",p[i].wt,p[i].id);
    }
    printf("%d\n",p[n-1].tt);
    return 0;
}