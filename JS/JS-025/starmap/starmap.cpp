//i'll not lie, goodbye to all of you
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int Cs;
const int N=507;
int e[N][N];
vector<int> d[N];
int deg[N];
bool vis[N];
vector<int> ring;
void del(int x,int y){
    // cerr<<x<<" "<<y<<endl;
    d[x].erase(find(d[x].begin(),d[x].end(),y));
    d[y].erase(find(d[y].begin(),d[y].end(),x));
    // cerr<<x<<" "<<y<<endl;
}
bool fl1;int n;
bool dfs(int x,int y){
    ring.push_back(x),vis[x]=1;
    for(int i:d[x]){
        if(i==y) continue;
        if(i==ring[0]) return 1;
        if(vis[i]){fl1=1;continue;}
        if(dfs(i,x)) return 1;
    }
    ring.pop_back();
    return 0;
}
bool dfs2(int x){
    ring.push_back(x),vis[x]=1;
    bool fl=0;
    for(int i:d[x]){
        if(vis[i]) continue;
        fl=1;
        if(dfs2(i)) return 1;
    }
    if(!fl) return 1;
    ring.pop_back();
    return 0;
}
void solve(){
    if(ring.size()<=2) return;
    for(int j=ring.size()-1;j>=2;j--)
    invert({ring[0],ring[j],ring[j-1]});
}
short reach[1<<28];int val[1<<18];
void did(int x){
    vector<int> tmp;
    for(int i=0;i<n;i++) if(x>>i&1) tmp.push_back(i+1);
    invert(tmp);
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
        ::n=n;
    if(Cs>=5&&Cs<=7){
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) e[i][j]=0;
        for(int i=1;i<=n;i++) deg[i]=0,d[i].clear();
        for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++) if(e[i][j]==0) d[i].push_back(j),d[j].push_back(i),deg[i]++,deg[j]++;
        }
        int ans=0;
        for(int i=1;i<=n;i++) ans+=deg[i]%2;
        ans/=2;
        report(n*(n-1)/2-ans);
        for(int _=1;_<=n;_++){fl1=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++) vis[j]=0;
            if(dfs(i,i)){
                for(int i=0;i+1<ring.size();i++) del(ring[i],ring[i+1]);
                del(ring[0],ring.back());
                solve();
                ring.clear();
            }
        }}
        end:;
        for(int i=1;i<=n;i++){
            if(deg[i]%2==0) continue;
            for(int j=1;j<=n;j++) vis[j]=0;
            if(dfs2(i)){
                for(int i=0;i+1<ring.size();i++) del(ring[i],ring[i+1]);
                solve();
                ring.clear();
            }
        }
        return;
    }else{
        int cnt=0,cur=0;
        for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) e[i][j]=cnt++;
        for(int i=0;i<m;i++) cur|=(1<<e[min(u[i],v[i])][max(u[i],v[i])]);
        for(int i=0;i<(1<<n);i++){
            if(__builtin_popcount(i)!=k) continue;
            val[i]=0;
            for(int j=1;j<=n;j++) if(i>>j-1&1) for(int l=j+1;l<=n;l++) if(i>>l-1&1) val[i]|=(1<<e[j][l]);
        }
        for(int i=0;i<(1<<cnt+1);i++) reach[i]=0;
        reach[cur]=1;
        queue<int> q;q.push(cur);
        while(q.size()){
            int x=q.front();
            q.pop();
            for(int i=0;i<(1<<n);i++){
                if(__builtin_popcount(i)!=k) continue;
                if(reach[x^val[i]]) continue;
                reach[x^val[i]]=i;
                q.push(x^val[i]);
            }
        }
        pair<int,int> mx={0,0};
        for(int i=(1<<cnt+1)-1;~i;i--){
            if(!reach[i]) continue;
            mx=max(mx,{__builtin_popcount(i),i});
        }
        report(mx.first);
        int j=mx.second;
        while(j!=cur){
            did(reach[j]),j=j^val[reach[j]];
        }
        return;
    }
    cerr<<"Hello World!"<<endl;
}

void init(int c, int t) {
    Cs=c;return;
}
//finally... time to end