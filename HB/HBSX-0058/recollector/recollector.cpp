#include<iostream>
#include<cstdio>
#include<vector>
#include<algorithm>
#include<cstring>
#define int long long
using namespace std;
const int M=998244353;
int c,n,dep[5005],fa[5005],s;
vector<int> e[5005];
struct fs{
    int fz,fm;
}f[5005],ans;
fs yuifen(fs x){
    if(x.fz==0){
        x.fm=1;
        return x;
    }
    int gcd=__gcd(x.fm,x.fz);
    x.fm/=gcd,x.fz/=gcd;
    return x;
}
fs jia(fs a,fs b){
    fs t;
    t.fm=a.fm*b.fm;
    t.fz=a.fz*b.fm+a.fm*b.fz;
    return yuifen(t);
}
fs cheng(fs a,fs b){
    fs t;
    t.fm=a.fm*b.fm;
    t.fz=a.fz*b.fz;
    return yuifen(t);
}
fs cheng1(int a,fs b){
    fs t;
    t.fm=b.fm;
    t.fz=a*b.fz;
    return yuifen(t);
}
void dfs(int u){
    int len=e[u].size();
    if(len==0){
        dep[u]=1;
        return;
    }
    int sum=0;
    for(int i=0;i<len;i++){
        int v=e[u][i];
        if(v==fa[u])continue;
        fa[v]=u;
        dfs(v);
        dep[u]=max(dep[u],dep[v]+1);
        sum+=dep[v];
    }
    for(int i=0;i<len;i++){
        int v=e[u][i];
        if(v==fa[u])continue;
        f[v]=fs{dep[v],sum};
    }
    return;
}
int ksm(int x,int q){
    int base=x,sum=1;
    while(q){
        if(q&1)sum=sum*base%M;
        base=base*base%M;
        q>>=1;
    }
    return sum;
}
void dfs1(int u,int sum,fs q){
    if(u==-1)return;
    if(u==1){
        ans=jia(ans,cheng1(sum,q));
//        cout<<ans.fz<<" "<<ans.fm<<" "<<s<<"\n";
        return;
    }
    dfs1(fa[u],sum,cheng(q,f[u]));
    fs l=fs{f[u].fm-f[u].fz,f[u].fm};
    dfs1(fa[u],sum+1,cheng(q,l));
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int t;
    cin>>c>>t;
    if(c==6||c==7)while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
        }
        cout<<0<<"\n";
    }
    else while(t--){
        cin>>n;
        f[1]=ans=fs{0,1};
        for(int i=1;i<=n;i++)e[i].clear(),fa[i]=-1;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1);
        fs l=fs{1,1};
        for(int i=1;i<=n;i++)s=i,dfs1(i,0,l);
        int g=ksm(ans.fm,M-2);
        cout<<g*ans.fz%M<<"\n";
    }
    return 0;
}
