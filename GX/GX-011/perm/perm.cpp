#include "perm.h"

void init(int c,int t){
    return;
}

std::vector<int> perm(int n){
    bool vis[n];
    std::vector<int>a(n);
    for(int i=0;i<n;i++) a[i]=vis[i]=0;
    int k=1,x=n,y=n;
    int res,pos;
    for(int i=0;res&&i<n;i++){
        pos=i;
        res=query(i+1,n-1);
        if(res<x){
            x=res;
            a[i]=res+1;
            vis[res]=1;
        }
    }
    for(int i=n-1;i>pos;i--){
        res=query(0,i-1);
        if(res<y){
            y=res;
            a[i]=res+1;
            vis[res]=1;
        }
    }
    int tmp;
    for(int i=0;i<pos;i++){
        if(a[i]) tmp=a[i];
        else{
            while(vis[tmp]) tmp++;
            a[i]=tmp+1;
            vis[tmp]=1;
        }
    }
    for(int i=n-1;i>pos;i--){
        if(a[i]) tmp=a[i];
        else{
            while(vis[tmp]) tmp++;
            a[i]=tmp+1;
            vis[tmp]=1;
        }
    }
    for(int i=0;i<n;i++) a[i]--;
    return a;
}