#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t){
    return;
}
const int N=15,M=100;
int id[N][N];
bitset<M> f[M];
int tot,cnt,n,k;
int sta[N];
vector<int> choose[M];
void dfs(int i){
    if(i==k+1){
        tot++;
        for(int i=1;i<=k;i++){
            for(int j=i+1;j<=k;j++){
                f[tot][id[sta[i]][sta[j]]]=1;
            }
        }
        for(int i=1;i<=k;i++){
            choose[i].emplace_back(sta[i]);
        }
        f[tot][cnt+tot]=1;
        return;
    }
    for(int j=sta[i-1]+1;j<=n;j++){
        sta[i]=j;
        dfs(i+1);
    }
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    cnt=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            id[i][j]=++cnt;
        }
    }
    ::n=n,::k=k;
    tot=0,dfs(1);
    for(int i=1;i<=cnt;i++){
        int p=i;
        while(p<=tot&&f[p][i]==0) p++;
        if(p>tot) continue;
        swap(f[p],f[i]);
        for(int j=1;j<=tot;j++){
            if(j!=i&&f[j][i]) f[j]^=f[i];
        }
    }
    // for(int i=1;i<=tot;i++){
    //     for(int j=1;j<=cnt;j++) fprintf(stderr,"%c",f[i][j]+'0');
    //     fprintf(stderr,"|");
    //     for(int j=1;j<=tot;j++) fprintf(stderr,"%c",f[i][cnt+j]+'0');
    //     fprintf(stderr,"\n");
    // }
    for(int i=1;i<=tot;i++) f[i].reset(),choose[i].clear();
}
