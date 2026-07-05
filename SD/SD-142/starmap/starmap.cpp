#include "starmap.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}
const int N=505;
int w[N][N],now[N];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    std::vector<int> deg(n,0);
    for(int i=0;i<m;i++)++deg[u[i]-1],++deg[v[i]-1];
    int res=0,s1=0,flag=1;
    for(int i=0;i<n;i++){
        if((k-1)%2==0&&(n-1-deg[i])%2!=0)res+=n-2;
        else res+=n-1;
        flag&=((n-1-deg[i])%2==0);
        s1+=(n-1-deg[i])/2;
    }
    res/=2;
    if((k*(k-1)/2)%2==0&&((res-m)&1))--res;
    if(flag&&(s1&1)&&(k&1)&&(((k-1)/2)%2==0))res-=2;
    report(res);
    if(k==3){
        for(int i=0;i<n;i++)now[i]=0;
        for(int i=0;i<n;i++)
            for(int j=0;j<n;j++)if(i!=j)w[i][j]=1;
        for(int i=0;i<m;i++)w[u[i]-1][v[i]-1]=w[v[i]-1][u[i]-1]=0;
        int lst=-1;
        for(int i=0;i<n;i++){
            if((n-1-deg[i])&1){
                if(lst==-1)lst=i;
                else{
                    w[lst][i]^=1;
                    w[i][lst]^=1;
                    lst=-1;
                }
            }
        }
        for(int i=1;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(w[i][j])invert({1,i+1,j+1});
            }
        }
    }
}

