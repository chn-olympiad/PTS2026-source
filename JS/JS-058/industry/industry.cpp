#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N=100005;
vector<int> a[N];
int c5[N];
void c5dfs(int u,int fa){
    c5[u]=0;
    if(a[u].size()==1 && fa)
        c5[u]=1;
    for(int i:a[u]){
		if(i==fa)continue;
        c5dfs(i,u);
        c5[u]+=10*c5[i];
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,n;cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    int q;cin>>q;
    if(c==5 || c==6){
        while(q--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            c5dfs(s,0);
            int cnt=1;
            for(int i=1;i<=n;i++)cnt+=(bool)(c5[i]>c5[t]);
            cout<<bool(cnt<=r)<<'\n';
        }
        return 0;
    }
}











