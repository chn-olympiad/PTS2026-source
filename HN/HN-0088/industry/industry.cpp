#include<bits/stdc++.h>
using namespace std;
#define rint register int

int c,n,x,y,m,s,t,ox,oy,r,sz[100005],dep[100005],dp[100005][17];
vector<int>e[100005],v;
inline void dfs(rint cur,rint fa){
    sz[cur]=1;
    for(auto y:e[cur]){
        if(y==fa)continue;
        dfs(y,cur);
        sz[cur]+=sz[y];
    }
    v.push_back(sz[cur]);
}
inline void init(rint cur,rint fa){
    dep[cur]=dep[fa]+1,dp[cur][0]=fa;
    for(rint i=1;i<=16;i++)dp[cur][i]=dp[dp[cur][i-1]][i-1];
    for(auto y:e[cur]){
        if(y==fa)continue;
        init(y,cur);
    }
}
inline int lca(rint x,rint y){
    if(dep[x]<dep[y])swap(x,y);
    rint d=dep[x]-dep[y];
    for(rint i=0;i<=16;i++)if((d>>i)&1)x=dp[x][i];
    if(x==y)return x;
    for(rint i=16;i>=0;i--){
        if(dp[x][i]!=dp[y][i]){
            x=dp[x][i];
            y=dp[y][i];
        }
    }
    return dp[x][0];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c;
    if(c==2){
        cin>>n;
        for(rint i=1;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y),e[y].push_back(x);
        }
        init(1,0);
        cin>>m;
        while(m--){
            cin>>s>>t>>ox>>oy>>r;
            if(ox&&oy)cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
            else if(!ox&&!oy)cout<<(s==t)<<"\n";
            else cout<<"1\n";
        }
        return 0;
    }
    cin>>n;
    for(rint i=1;i<n;i++){
        cin>>x>>y;
        e[x].push_back(y),e[y].push_back(x);
    }
    cin>>m;
    while(m--){
        cin>>s>>t>>ox>>oy>>r;
        v.clear();
        dfs(s,0);
        sort(v.begin(),v.end());
        v.erase(unique(v.begin(),v.end()),v.end());
        rint res=lower_bound(v.begin(),v.end(),sz[t])-v.begin();
        if(v.size()-res<=r)cout<<"1\n";
        else cout<<"0\n";
    }
    return 0;
}