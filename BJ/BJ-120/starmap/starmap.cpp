#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
using namespace std;
bool dis[270000005];
short fr[270000005];
int n,k,id[15][15],tot,op[105],node[25],cnt,s,t,ans;
vector<int>inv[105];
void dfs(int x,int y){
    if(x==n+1){
        if(y!=k)return;
        //op[++cnt]=z;
        int z=0;
        for(int i=1;i<=k;i++)
            for(int j=i+1;j<=k;j++){
                z|=(1<<id[node[i]][node[j]]);
            }
            //cout<<cnt<<":"<<z<<"\n";
        op[++cnt]=z;
        for(int i=1;i<=k;i++)inv[cnt].pb(node[i]);
        //cout<<"\n";
        return;
    }
    if(y<k)node[y+1]=x,dfs(x+1,y+1);
    dfs(x+1,y);
}
void init(int c, int t) {
    return;
}
void starmap(int nn, int m, int kk, int p, std::vector<int> u,
    std::vector<int> v) {
        /*
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
    */
    tot=-1;s=0;n=nn;cnt=0;k=kk;ans=m;
    memset(dis,0,sizeof dis);
    for(int i=1;i<=n;i++)
        for(int j=i+1;j<=n;j++)id[i][j]=++tot;

    for(int i=0;i<m;i++){
        if(u[i]>v[i]){
            int t=u[i];
            u[i]=v[i];
            v[i]=t;
        }
        s|=(1<<(id[u[i]][v[i]]));
    }
    dfs(1,0);
    queue<int>q;
    q.push(s);dis[s]=1;
    int flg=1;
    while(flg==1&&!q.empty()){
        int x=q.front();q.pop();
        //cout<<x<<":\n";
        for(int i=1;i<=cnt;i++){
            int y=x^op[i];
            if(dis[y]==0){
                dis[y]=1;
                fr[y]=x;
                int tmp=__builtin_popcount(y);
                if(tmp>ans)ans=tmp,t=y;
                q.push(y);
                if(ans==n*(n-1)/2){
                    flg=0;
                    //cout<<"perfect!";
                    break;
                }
                //cout<<"->"<<y<<"\n";
            }
        }
    }
    report(ans);
    while(t!=s){
        int p=fr[t];
        //cout<<p<<"->"<<t<<"\n";
        for(int i=1;i<=cnt;i++){
            if((p^t)==op[i])invert(inv[i]);
        }
        //invert(inv[p^t]);
        t=p;
    }
}
