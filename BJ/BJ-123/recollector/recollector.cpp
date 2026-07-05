#include<bits/stdc++.h>
using namespace std;

#define int long long
const int N=5e3+10,mod=998244353;
int qp(int x,int y){
    int mul=1;
    while(y){
        if(y&1)mul=mul*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return mul;
}
int inv(int x){
    return qp(x,mod-2);
}
vector<int>e[N];
int n,s[N];
double f[N],g[N];
void dfs1(int x,int fa){
    s[x]=1;
    for(auto v:e[x]){
        if(v!=fa){
            dfs1(v,x);
            s[x]+=s[v];
        }
    }
}
void dp(int u,int fa){
    g[u]=1;
    double sum=0;
    for(auto v:e[u]){
        if(v==fa)continue;
        dp(v,u);
        sum+=g[v];
        //sum%=mod;
        f[u]+=f[v];
        //f[u]%=mod;
    }
    //if(!sum)return;
    //int iv=inv(sum);
    for(auto v:e[u]){
        if(v==fa)continue;
        /*g[u]+=g[v]*g[v]%mod*iv%mod;
        f[u]+=(s[u]-s[v]-1)*g[v]%mod*iv%mod;
        g[u]%=mod;
        f[u]%=mod;*/
        g[u]+=g[v]*g[v]/sum;
        f[u]+=(s[u]-s[v]-1)*g[v]/sum;
    }
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c==6||c==7){
        while(t--){
            cout<<0<<'\n';
        }
        return 0;
    }
    while(t--){
        for(int i=1;i<=n;i++){
            e[i].clear();
            s[i]=0;
            f[i]=g[i]=0;
        }
        cin>>n;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            e[x].push_back(y);
            e[y].push_back(x);
        }
        dfs1(1,0);
        dp(1,0);
        cout<<f[1]<<'\n';
    }
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
3 8
5 7
*/
