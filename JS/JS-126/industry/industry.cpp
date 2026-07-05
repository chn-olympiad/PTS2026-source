#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int len=1e5+5;
ll c,n,m,s[len],dep[len];
vector<int> e[len];
void dfs(int u,int fa){
    for(int i=0;i<e[u].size();i++){
        int v=e[u][i];
        if(v==fa) continue;
        dep[v]=dep[u]+1;
        s[u]++;
        dfs(v,u);
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++){
        ll s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(ox==0&&oy==0){
            dfs(ox,0);
            ll cnt=1;
            for(int i=1;i<=n;i++){
                if(dep[i]>dep[oy]) cnt++;
            }
            if(cnt<=r) cout<<1<<'\n';
            else cout<<0<<'\n';
        }
    }
    return 0;
}
