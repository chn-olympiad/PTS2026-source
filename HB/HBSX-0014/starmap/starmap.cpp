#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505,inf=1e9;

int C;

void init(int c, int t) {
    C=c;
    return;
}

vector<vector<int> > s;
set<vector<int> > an;
vector<int> nw;
int n,m,p,k;

void dfs(int d,int cnt){
    if(d==n+1){
        if(cnt==k){
            s.push_back(nw);
        }
        return;
    }
    dfs(d+1,cnt);
    if(cnt<k)
        nw.push_back(d),
        dfs(d+1,cnt+1),
        nw.pop_back();
}

bool vis[N][N];

int count(const vector<int> &x){
    int cnt=0;
    for(int i=0;i<k;++i){
        for(int j=i+1;j<k;++j){
            cnt+=vis[x[i]][x[j]];
        }
    }
    return cnt;
}

void change(const vector<int> &x){
    for(int i=0;i<k;++i){
        for(int j=i+1;j<k;++j){
            vis[x[i]][x[j]]^=1;
        }
    }
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ::n=n;::m=m;::p=p;::k=k;
    an.clear();s.clear();nw.clear();
    memset(vis,0,sizeof(vis));
    for(int i=0;i<m;++i)
        if(u[i]<v[i])
            vis[u[i]][v[i]]=1;
        else 
            vis[v[i]][u[i]]=1;
    dfs(1,0);
    while(1){
        int mi=inf;
        vector<int> mip;
        for(vector<int> i:s){
            int v=count(i);
            if(v<mi)
                mi=v,mip=i;
        }
        if(mi<k*(k-1)/2-mi){
            if(an.find(mip)!=an.end())an.erase(mip);
            else an.insert(mip);
            change(mip);
        }
        else break;
    }
    int ans=0;
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j){
            ans+=vis[i][j];
        }
    }
    report(ans);
    for(vector<int> i:an){
        invert(i);
    }
}