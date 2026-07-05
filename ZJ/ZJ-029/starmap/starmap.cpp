#include "starmap.h"
#include<bits/stdc++.h>
#define pa pair<int,int>
#define pa2 pair<int,pa>
#define fi first
#define se second
#define bc __builtin_popcount
#define N 505
using namespace std;
int Ceshidian;
void report(int x);
void invert(vector<int>s);
void init(int c,int t){
    Ceshidian=c;
    return;
}
int du[N];
bitset<N>edge[N];
int siz[N];
void bian(int u,int v){
    if(edge[u][v]){
        edge[u][v]=0;
        edge[v][u]=0;
        siz[u]++;
        siz[v]++;
    }
    else {
        edge[u][v]=1;
        edge[v][u]=1;
        siz[u]--;
        siz[v]--;
    }
    return;
}
// int tong[10000050],cnt=0;
int vis[N];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1;i<=n;i++){
        siz[i]=1;
        edge[i].set();
        edge[i][i]=0;
        edge[i][0]=0;
    }
    for(int i=0;i<m;i++){
        edge[u[i]][v[i]]=0;
        edge[v[i]][u[i]]=0;
        siz[u[i]]++;
        siz[v[i]]++;
    }
    int shao=0;
    for(int i=1;i<=n;i++){
        for(int j=0;j<=n;j++)vis[j]=0;
        int meiyou=0;
        for(int j=1;j<=n;j++){
            if(i==j)continue;
            meiyou+=edge[i][j];
        }
        stack<int>st;
        st.push(meiyou);
        vis[meiyou]=1;
        while(!st.empty()){
            int now=st.top();st.pop();
            for(int gandiao=1;gandiao<=k-1;gandiao++){
                int jianshao=gandiao;
                int xinzeng=k-1-gandiao;
                if(jianshao>now||xinzeng>(n-1-now))continue;
                int nnow=now-jianshao+xinzeng;
                if(!vis[nnow]){
                    st.push(nnow);
                    vis[nnow]=1;
                }
            }
        }
        for(int j=0;j<=n-1;j++){
            if(vis[j]){
                shao+=j;
                break;
            }
        }
    }
    shao/=2;
    int ans=n*(n-1)/2;
    report(ans-shao);
    if(k==3){
        vector<pa2>caozuo;
        // cerr<<111<<"\n";
        // return;
        int kongge=0;
        int now=1;
        while(kongge<=n+10){
            if(siz[now]+2<=n){
                // for(int i=0;i<=n;i++){
                //     cerr<<edge[now][i]<<" ";
                // }
                // cerr<<"\n";
                // return;
                int u=edge[now]._Find_first();
                int v=edge[now]._Find_next(u);
                // cerr<<now<<" "<<u<<" "<<v<<"\n";
                caozuo.push_back({now,{u,v}});
                bian(now,u);
                bian(now,v);
                bian(u,v);
                kongge=0;
            }
            else kongge++;
            if(now==n)now=1;
            else now++;
        }
        for(pa2 zhi:caozuo){
            vector<int>sum;
            sum.push_back(zhi.fi);
            sum.push_back(zhi.se.fi);
            sum.push_back(zhi.se.se);
            // cerr<<zhi.fi<<" "<<zhi.se.fi<<" "<<zhi.se.se<<"\n";
            invert(sum);
        }
    }
    return;
}
