#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c,int t){
    return;
}
int deg[505];
bool vis[505][505];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    for(int i=1;i<=n;i++) deg[i]=n-1;
    int ans=n*(n-1)/2;
    if(k&1){
        for(int i=0;i<m;i++) deg[u[i]]--,deg[v[i]]--;
        int cnto=0; for(int i=1;i<=n;i++) cnto+=(deg[i]&1);
        ans=n*(n-1)/2-cnto/2;
        if(!((k*(k-1)/2)&1)&&((ans^m)&1)&&(cnto==0)) ans-=2;
    }
    if(!((k*(k-1)/2)&1)) if((ans^m)&1) ans--;
    report(ans);
    if(k==3){
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) vis[i][j]=(i!=j);
        for(int i=0;i<m;i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=0;
        for(int i=1;i<=n;i++){
            int lst=0;
            for(int j=1;j<=n;j++){
                if(vis[i][j]){
                    if(!lst) lst=j;
                    else{
                        invert(vector<int>{i,j,lst});
                        vis[i][j]=vis[j][i]=0;
                        vis[i][lst]=vis[lst][i]=0;
                        vis[j][lst]^=1,vis[lst][j]^=1;
                        lst=0;
                    }
                }
            }
        }
    }
}
