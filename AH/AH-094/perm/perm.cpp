#include "perm.h"
const int N=3e4+10;
int a[N],b[N];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    for(int i=0;i<=n;i++) {a[i]=-1;b[i]=0;}
    std::vector<int> g;
    g.clear();
    int x=query(0,n-2),y=query(1,n-1);
    a[n-1]=x,a[0]=y;
    b[x]=b[y]=1;
    int minn=y,st=n;
    if(y==0) st=0;
    if(x==0) st=n-1;
    if(st!=0){
        for(int i=2;i<=n-1;i++){
            int t=query(i,n-1);
            if(t<minn){
                minn=t;
                a[i-1]=t;
                b[t]=1;
            }
            if(t==0){
                st=i-1;break;
            }
        }
    }
    minn=x;
    for(int i=n-3;i>=st;i--){
        int t=query(0,i);
        if(t<minn){
            minn=t;
            a[i+1]=t;
            b[t]=1;
        }
    }
    int g1=0,h=n-1,k=n-1;
    while(1){
        if(a[g1]>a[h]){
            for(int i=g1+1;;i++){
                if(a[i]!=-1){
                    g1=i;break;
                }
                while(b[k]==1) k--;
                b[k]=1;
                a[i]=k;
            }
        }else if(a[g1]<a[h]){
            for(int i=h-1;;i--){
                if(a[i]!=-1){
                    h=i;break;
                }
                while(b[k]==1) k--;
                b[k]=1;
                a[i]=k;
            }
        }else break;
    }
    for(int i=0;i<n;i++) g.push_back(a[i]);
    return g;
}
/*
尝试一直分别从左向右和从右向左缩
*/
