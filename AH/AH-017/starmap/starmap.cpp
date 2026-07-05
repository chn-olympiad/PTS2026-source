#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
vector<vector<int> >opt;
int res[N],f[N][N],vis[N];
void calc(int x,int y){
    f[x][y]^=1,f[y][x]^=1;
    if(f[x][y]==1)res[x]--,res[y]--;
    else res[x]++,res[y]++;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    opt.clear();
    for(int i=1;i<=n;i++){
        res[i]=n-1;vis[i]=0;
        for(int j=1;j<=n;j++){
            if(i==j)f[i][j]=1;
            else f[i][j]=0;
        }
    }
    for(int i=0;i<m;i++)calc(u[i],v[i]);
    if(k==2){
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(!f[i][j]){
                    f[i][j]=f[j][i]=1;
                    opt.push_back({i,j});
                }
            }
        }
        // printf("!!\n");
        report(n*(n-1)/2);
        for(auto X:opt)invert(X);
        return ;
    }
    while(1){
        int p1=-1,s1=1,p2=-1,s2=1,p=-1,flg=0;
        for(int i=1;i<=n;i++){
            if(res[i]&1){
                if(res[i]>s1){
                    s1=res[i],p1=i,flg=1;
                }
            }
            else{
                if(res[i]>s2){
                    s2=res[i],p2=i,flg=1;
                }
            }
        }
        if(flg==0)break;
        if(p2!=-1)p=p2;
        else p=p1;
        int lst=-1;
        for(int i=1;i<=n;i++){
            if(!f[p][i]){
                if(lst==-1)lst=i;
                else{
                    calc(p,lst);calc(lst,i);calc(p,i);
                    if(k==3){
                        opt.push_back({p,lst,i});
                    }
                    lst=-1;
                }
            }
        }
    }
    int w=0;
    for(int i=1;i<=n;i++)w+=res[i];
    w/=2;
    int A=n*(n-1)/2-w;
    report(A);
    if(k==3){
        if((int)X.size()>p)return ;
        for(auto X:opt)invert(X);
    }
}
//以后大概不会接触了?