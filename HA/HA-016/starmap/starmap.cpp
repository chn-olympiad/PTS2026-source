#include"starmap.h"
#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
typedef long long ll;
void init(int c,int t){
    return;
}
const int N=505;
bitset<N> g[N];
int n,m,k,p;
int ans;
vector<vector<int>> vec;
namespace Sub_5_to_7{
    set<int> s[N];
    set<int> S;
    inline void flp(int u,int v){
        if(!g[u][v]){
            g[u][v]=1,g[v][u]=1,ans--;
            s[u].insert(v);
            if(s[u].size()>=2) S.insert(u);
            s[v].insert(u);
            if(s[v].size()>=2) S.insert(v);
        }
        else{
            g[u][v]=0,g[v][u]=0,ans++;
            s[u].erase(v);
            if(s[u].size()<2) S.erase(u);
            s[v].erase(u);
            if(s[v].size()<2) S.erase(v);
        }
    }
    void solve(){
        S.clear();
        for(int i=1;i<=n;i++) s[i].clear();
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(g[i][j]){
                    s[i].insert(j);
                    s[j].insert(i);
                }
            }
        }
        for(int i=1;i<=n;i++){
            if(s[i].size()>=2) S.insert(i);
        }
        while(!S.empty()){
            int u=*S.begin();
            int v=*s[u].begin();
            int w=*++s[u].begin();
            vec.emplace_back(vector<int>{u,v,w});
            flp(u,v);
            flp(u,w);
            flp(v,w);
        }
    }
}
vector<int> now;
bool dfs(int u,int cnt){
    if(now.size()==k){
        if(cnt<=k*(k-1)/2-cnt) return false;
        for(auto x:now) for(auto y:now) if(x!=y) g[x][y]=g[x][y]^1;
        ans+=cnt+cnt-k*(k-1)/2;
        vec.push_back(now),now.clear();
        return true;
    }
    if(n-u+1<k-now.size()) return false;
    if(dfs(u+1,cnt)) return true;
    int nc=cnt;
    for(auto v:now) if(g[u][v]) nc++;
    now.push_back(u);
    if(dfs(u+1,nc)) return true;
    now.pop_back();
    return false;
}
void starmap(int n_,int m_,int k_,int p_,vector<int> us,vector<int> vs){
    n=n_,m=m_,k=k_,p=p_;
    for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) if(i!=j) g[i][j]=1; else g[i][j]=0;
    for(int i=0;i<m;i++) g[us[i]][vs[i]]=0,g[vs[i]][us[i]]=0;
    ans=m;
    vec.clear();
    if(k==3){
        Sub_5_to_7::solve();
    }
    else{
        while(dfs(1,0));
    }
    assert(ans<=n*(n-1)/2);
    report(ans);
    while(vec.size()>p) vec.pop_back();
    for(auto v1:vec) invert(v1);
    for(int i=1;i<=n;i++) g[i].reset();
}