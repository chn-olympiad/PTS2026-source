#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=5e2+7;
void init(int c,int t){return ;}
mt19937 rnd(chrono::steady_clock().now().time_since_epoch().count());
using uid=uniform_int_distribution<int>;
using pii=pair<int,int>;
#define SIZE(x) ((int)x.size())
#define fi first
#define se second
pii line(int u,int v){return {min(u,v),max(u,v)};}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
    if(k==2){
        vector<vector<bool> > vis;
        vis.assign(n+1,vector<bool>(n+1,false));
        for(int i=0;i<m;++i)
            vis[min(u[i],v[i])][max(u[i],v[i])]=true;
        report(n*(n-1)/2);
        for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)if(!vis[i][j])
            invert(vector<int>{i,j});
        return ;
    }
    if(k==3){
        vector<vector<bool> > vis;
        vis.assign(n+1,vector<bool>(n+1,true));
        for(int i=0;i<m;++i)
            vis[min(u[i],v[i])][max(u[i],v[i])]=false;
        int ans=n*(n-1)/2;
        vector<vector<int> > out;
        for(int u=1;u<n;++u)for(int v=u+1;v<n;++v)if(vis[u][v])for(int p=v+1;p<=n;++p)if(vis[u][p]&&vis[v][p]){
            out.push_back(vector<int>{u,v,p});
            vis[u][v]=vis[u][p]=vis[v][p]=false;
            break;
        }
        vector<set<int> > to(n+1,set<int>{});
        set<pii> que;
        for(int u=1;u<n;++u)for(int v=u+1;v<=n;++v)if(vis[u][v]==true){
            que.insert(line(u,v));
            to[u].insert(v);
            to[v].insert(u);
        }
        while(!que.empty()){
            pii now=*que.begin();
            if(SIZE(to[now.se])>1) swap(now.fi,now.se);
            if(SIZE(to[now.fi])>1){
                int nx=*to[now.fi].begin();
                if(nx==now.se) nx=*--to[now.fi].end();
                vector<int> pre=vector<int>{now.fi,now.se,nx};
                sort(pre.begin(),pre.end());
                out.push_back(pre);
                que.erase(line(now.fi,now.se));
                to[now.fi].erase(now.se),to[now.se].erase(now.fi);
                que.erase(line(now.fi,nx));
                to[now.fi].erase(nx),to[nx].erase(now.fi);
                if(que.find(line(now.se,nx))!=que.end()){
                    que.erase(line(now.se,nx));
                    to[now.se].erase(nx),to[nx].erase(now.se);
                    continue;
                }
                que.insert(line(now.se,nx));
                to[now.se].insert(nx),to[nx].insert(now.se);
                continue;
            }
            --ans;
            que.erase(que.begin());
        }
        report(ans);
        for(vector<int> p:out) invert(p);
        return ;
    }
    vector<vector<bool> > now;
    now.assign(n+1,vector<bool>(n+1,true));
    for(int i=0;i<m;++i)
        now[min(u[i],v[i])][max(u[i],v[i])]=false;
    vector<bool> vis(n+1,false);
    int ans=m;
    vector<vector<int> > out;
    for(int c=1;c<=50000;++c){
        vector<vector<bool> > tmp=now;
        vector<vector<int> > pout;
        for(int a=1;a<=p;++a){
            for(int i=1;i<=n;++i) vis[i]=false;
            vector<int> nx;
            for(int i=1,u;i<=k;++i){
                while(vis[u=uid(1,n)(rnd)]);
                vis[u]=true;
                nx.push_back(u);
            }
            sort(nx.begin(),nx.end());
            pout.push_back(nx);
            for(int u=1;u<=n;++u)for(int v=u+1;v<=n;++v)if(vis[u]&&vis[v])
                tmp[u][v]=!tmp[u][v];
            int cnt=0;
            for(int u=1;u<=n;++u)for(int v=u+1;v<=n;++v)if(tmp[u][v]==false)
                ++cnt;
            if(cnt>ans){
                ans=cnt;
                out=pout;
            }
        }
    }
    report(ans);
    for(vector<int> p:out) invert(p);
    return ;
}