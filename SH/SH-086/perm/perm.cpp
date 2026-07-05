#include "perm.h"
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    std::vector<int>p(n,-1);
    bool a[n]={};
    int k;
    for(k=0;!a[0];k++){
        int t=query(k+1,n-1);
        if(!a[t])a[p[k]=t]=true;
    }
    for(int i=n-1;i>=k;i--){
        int t=query(0,i-1);
        if(!a[t])a[p[i]=t]=true;
    }
    int i=0,j=n-1,x,y,t=n-1;
    while(i<k&&j>=k)
        if(p[i]!=-1)x=p[i++];
        else if(p[j]!=-1)y=p[j--];
        else{
            while(a[t])t--;
            if(x>y)a[p[i++]=t]=true;
            else a[p[j--]=t]=true;
        }
    while(i<k){
        if(p[i]==-1){
            while(a[t])t--;
            a[p[i]=t]=true;
        }
        i++;
    }
    while(j>=k){
        if(p[j]==-1){
            while(a[t])t--;
            a[p[j]=t]=true;
        }
        j--;
    }
    return p;
}
