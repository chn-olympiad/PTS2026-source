#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=2005,inf=1e9;
void init(int c,int t){
    return ;
}
int l[N],r[N],s=N-2,t=N-1,siz[N];
bitset<N>f[N];
void add(int pos,int x,int y){l[pos]=max(l[pos],x),r[pos]=min(r[pos],y);}
void del(int pos,int x,int y){for(int i=x;i<=y;i++) f[pos][i]=1;}
struct Node{
    int y,s,id;
};
vector<Node>a[N];
void add_edge(int x,int y){
    a[x].push_back(Node{y,1,siz[y]++});
    a[y].push_back(Node{x,0,siz[x]++});
}
void build(int n){
    for(int i=0;i<n;i++){
        add_edge(s,i);
        for(int j=l[i];j<=r[i];j++)
            if(!f[i][j]) add_edge(i,j+n);
        add_edge(i+n,t);
    }
}
namespace Dinic{
    int lst[N],dep[N];
    bool bfs(){
        memset(lst,0,sizeof(lst));
        memset(dep,-1,sizeof(dep));
        queue<int>q;
        q.push(s),dep[s]=0;
        while(!q.empty()){
            int x=q.front();
            q.pop();
            for(Node i:a[x])
                if(i.s&&dep[i.y]<0){
                    dep[i.y]=dep[x]+1;
                    q.push(i.y);
                }
        }
        return dep[t]>=0;
    }
    int dfs(int x,int lim){
        if(x==t) return lim;
        for(int id=lst[x];id<siz[x];id++){
            lst[x]=id;
            Node &i=a[x][id];
            if(!i.s||dep[i.y]!=dep[x]+1) continue ;
            int t=dfs(i.y,min(i.s,lim));
            if(t){
                i.s-=t;
                a[i.y][i.id].s+=t;
                return t;
            }
        }
        return 0;
    }
    void solve(){
        int ans=0,sum;
        while(bfs())
            while(sum=dfs(s,inf)) ans+=sum;
    }
}
vector<int>perm(int n){
    vector<int>ans(n,-1);
    for(int i=0;i<N;i++){
        l[i]=0,r[i]=n-1;
        f[i].reset();
        siz[i]=0,a[i].clear();
    }
    for(int i=0;i<n-1;i++){
        int x=query(0,i);
        for(int j=0;j<x;j++) add(j,0,i);
        del(x,0,i);
        x=query(i+1,n-1);
        for(int j=0;j<x;j++) add(j,i+1,n-1);
        del(x,i+1,n-1);
    }
    build(n);
    Dinic::solve();
    for(int i=0;i<n;i++){
        for(Node j:a[i])
            if(j.y>=n&&!j.s) ans[j.y-n]=i;
    }
    return ans;
}