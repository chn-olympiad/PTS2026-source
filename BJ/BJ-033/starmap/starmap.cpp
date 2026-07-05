#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int edcl;
void init(int c, int t) {
    srand(time(0));
    edcl=0;
    return;
}
int cnte;
int edn[10][10];
int edu[100];
int edv[100];
int start;
int opt[100],cntopt;
vector<int> optk[100];
bool dfsopta[100];
void dfsopt(int x,int y,int n,int k){
    if(x>k){
        cntopt++;
        int nopt=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(dfsopta[i]&&dfsopta[j])nopt|=(1<<edn[i][j]);
            }
            if(dfsopta[i])optk[cntopt].push_back(i);
        }
        opt[cntopt]=nopt;
        return;
    }
    for(int i=y+1;i<=n;i++){
        dfsopta[i]=1;
        dfsopt(x+1,i,n,k);
        dfsopta[i]=0;
    }
    return;
}
bool vis[300000000];
int dfsa[505];
int ans=-1;
int ansa[505],ansp;
bool dfsend=0;
bool evk=0;
int mxa=0;
void dfs(int x,int edge,int p){
    if(rand()%10000==0&&clock()>edcl)dfsend=1;
    if(dfsend||vis[edge])return;
    vis[edge]=1;
    int cnt=0;
    for(int i=0;i<=30;i++)cnt+=(edge>>i)&1;
    if(cnt>ans){
        memcpy(ansa,dfsa,sizeof(dfsa));
        ansp=x-1;
        ans=cnt;
        if(ans==mxa)dfsend=1;
        if(evk&&ans==mxa-1)dfsend=1;
    }
    if(x>p)return;
    for(int i=1,k;i<=cntopt;i++){
        k=rand()%cntopt+1;
        dfsa[x]=k;
        dfs(x+1,edge^opt[k],p);
    }
    return;
}
int optper[100];
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    evk=0;
    mxa=n*(n-1)/2;
    if(p==4||p==5)evk=1;
    cnte=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            edn[i][j]=(++cnte)-1;
            edu[cnte]=i;
            edv[cnte]=j;
        }
    }
    start=0;
    for(int i=0;i<m;i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        start|=(1<<edn[u[i]][v[i]]);
    }
    for(int i=1;i<=99;i++)optper[i]=i;
    cntopt=0;
    memset(dfsopta,0,sizeof(dfsopta));
    memset(opt,0,sizeof(opt));
    for(int i=0;i<=99;i++)optk[i].clear();
    dfsopt(1,0,n,k);
    memset(vis,0,sizeof(vis));
    ans=-1;
    dfsend=0;
    edcl+=0.575*CLOCKS_PER_SEC;
    dfs(1,start,p);
    report(ans);
    for(int i=1;i<=ansp;i++){
        invert(optk[ansa[i]]);
    }
    /*
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
    */
    return;
}
