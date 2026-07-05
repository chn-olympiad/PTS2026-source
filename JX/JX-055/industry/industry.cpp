#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1e5+10;
int c,n,t,f[N][22],d[N],du[N],rt;
vector<int>a[N];
void dfs(int u,int fa){
    f[u][0]=fa;
    d[u]=d[fa]+1;
    for(int i=1;i<=20;i++){
        f[u][i]=f[f[u][i-1]][i-1];
    }
    for(int i=0;i<a[u].size();i++){
        int v=a[u][i];
        if(v==fa)continue;
        dfs(v,u);
    }
}
int lca(int u,int v){
    if(d[u]<d[v])swap(u,v);
    for(int i=20;i>=0;i--){
        if(d[f[u][i]]>=d[v])u=f[u][i];
    }
    if(u==v)return u;
    for(int i=20;i>=0;i--){
        if(f[u][i]!=f[v][i]){
            u=f[u][i],v=f[v][i];
        }
    }
    return f[u][0];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
        du[u]++,du[v]++;
        if(du[u]==n-1)rt=u;
        if(du[v]==n-1)rt=v;
    }
    cin>>t;
    if(c==2){
        dfs(1,0);
        while(t--){
            int s,t,ox,oy,r;
            cin>>s>>t>>ox>>oy>>r;
            if(ox+oy==0){
                if(s==t)cout<<"1\n";
                else cout<<"0\n";
            }
            else if(ox+oy==1){
                cout<<"1\n";
            }
            else{
                int dis=d[s]+d[t]-2*d[lca(s,t)]+1;
                cout<<dis<<'\n';
            }
        }
        return 0;
    }
    while(t--){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        if(s==t){
            cout<<"1\n";
        }
        else if(ox+oy==0){
            if(s==rt||t==rt){
                if(r==1)cout<<"0\n";
                else cout<<"1\n";
            }
            else{
                if(r<=2)cout<<"0\n";
                else cout<<"1\n";
            }
        }
        else if(ox+oy==1){
            if(s==rt||t==rt){
                if(r==1)cout<<"1\n";
                else cout<<"2\n";
            }
            else{
                if(r==1)cout<<"1\n";
                else if(r==2)cout<<"2\n";
                else cout<<"3\n";
            }
        }
        else{
            if(s==rt||t==rt){
                if(r==1)cout<<"2\n";
                else cout<<"4\n";
            }
            else{
                if(r==1)cout<<"3\n";
                else if(r==2)cout<<"7\n";
                else cout<<"9\n";
            }
        }
    }
    return 0;
}
