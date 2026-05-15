int AR=0,AW=0,WR=0,WW=0;
semaphore okr=0,okw=0, m=1;
Reader:
wait(m);
if(AW+WW>0){
    WR++;
}else{
    AR++;
    signal(okr);
}
signal(m);
wait(okr);
CS
wait(m);
AR--;
if(AR==0 && WW>0){
    AW++;
    WW--;
    signal(okw);
}
signal(m);
Writer:
wait(m);
if(AW+AR>0){
    WW++;
}else{
    AW++;
    signal(okw);
}
signal(m);
wait(okw);
CS
wait(m);
AW--;
if(WW>0){
    AW++;
    WW--;
    signal(okw);
}else if(WR>0){
    while(WR>0){
        WR--;
        AR++; 
        signal(okr);
    }
}
signal(m);