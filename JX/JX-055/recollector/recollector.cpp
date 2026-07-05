#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5100,mod=998244353;
vector<int>a[N];
int c,t,n,so[N],l[N],fa[N],fl[N],siz[N],tot[N],ans=0,lf[N];
int ksm(int a,int b){
    int rt=1;
    while(b){
        if(b%2)rt=rt*a%mod;
        b/=2;
        a=a*a%mod;
    }
    return rt;
}
void ddfs(int u,int f){
    fa[u]=f;
    siz[u]=1;
    tot[u]=0;
    lf[u]=1;
    for(int i=0;i<a[u].size();i++){
        int v=a[u][i];
        if(v==f)continue;
        ddfs(v,u);
        if(v==so[u])l[u]=l[v]+1;
        siz[u]+=siz[v];
        tot[u]+=l[v];
        lf[u]=0;
    }
}
void dfs(int p){
    if(p>n){
        for(int i=1;i<=n;i++)l[i]=1;
        ddfs(1,0);
        int num=0;
        for(int i=2;i<=n;i++)num+=siz[i]*(1-fl[i]);
        int p=1;
        for(int i=1;i<=n;i++){
            if(lf[i])continue;
            p=p*l[so[i]]%mod;
            p=p*ksm(tot[i],mod-2)%mod;
        }
        ans+=num*p;
        ans%=mod;
        return;
    }
    for(int i=0;i<a[p].size();i++){
        if(a[p][i]!=fa[p]){
            so[p]=a[p][i];
            fl[a[p][i]]=1;
            dfs(p+1);
            so[p]=0;
            fl[a[p][i]]=0;
        }
    }
    if(lf[p]==1)dfs(p+1);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n;
        ans=0;
        for(int i=1;i<=n;i++){
            a[i].clear();
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            a[u].push_back(v);
            a[v].push_back(u);
        }
        ddfs(1,0);
        dfs(1);
        cout<<ans<<'\n';
    }
    return 0;
}
