#include<bits/stdc++.h>
using namespace std;
vector<int> a[100009];
int c,n,m,s,t,ox,oy,r;
vector<int> b[100009];
int dep[100009];
void dfs(int x,int fa){
    int l=a[x].size();
    if(l==1 && fa!=0){
        dep[x]=1;
        return ;
    }
    int res=0;
    for(int i=0;i<l;++i){
        if(a[x][i]==fa) continue;
        dfs(a[x][i],x);
        res=max(res,dep[a[x][i]]);
    }
    dep[x]=res+1;
}
int bfs(int x,int fa,int z){
    int l=a[x].size();
    if(x==z) return 1;
    if(l==1 && fa) return 0;
    for(int i=0;i<l;++i){
        if(a[x][i]==fa) continue;
        int res=bfs(a[x][i],x,z);
        if(res) return res+1;
    }
    return 0;
}

void solve(){
    cin>>s>>t>>ox>>oy>>r;
    if(r==1){
        if(ox==0){
            cout<<"1\n";
            return ;
        }
        cout<<bfs(s,0,t)<<"\n";
        return ;
    }
    int len=b[s].size();
    if(!len){
        for(int i=1;i<=n;++i) dep[i]=0;
        dfs(s,0);
        int ma=0;
        for(int i=1;i<=n;++i){
            if(i==s) continue;
            ma=max(ma,dep[i]);
        }
        for(int i=1;i<=n;++i){
            if(dep[i]==ma) b[s].push_back(i);
        }
        len=b[s].size();
    }
    for(int i=0;i<len;++i){
        if(t==b[s][i]){
            cout<<1<<"\n";
            return ;
        }
    }
    cout<<0<<"\n";
    return ;


}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c;
    cin>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }

    cin>>m;
    for(int i=1;i<=m;++i){
        solve();
    }

    return 0;
}
