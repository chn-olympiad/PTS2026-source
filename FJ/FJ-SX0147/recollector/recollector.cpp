#include<bits/stdc++.h>
#define int long long
using namespace std;
int read();
const int mod=998244353;
int c,t,n,f[5010],ans,siz[5010];
vector<int>a[5010];
int qp(int x,int p){
    int ret=1;
    while(p){
        if(p&1)ret=ret*x%mod;
        x=x*x%mod;
        p>>=1;
    }
    return ret;
}
void dfs(int x,int p){
    int s=0;
    siz[x]=1;
    for(int i=0;i<a[x].size();i++){
        if(a[x][i]==p)continue;
        dfs(a[x][i],x);
        s+=f[a[x][i]];
        siz[x]+=siz[a[x][i]];
    }
    if(s==0){
        f[x]=1;
        return;
    }
    s=qp(s,mod-2);
    for(int i=0;i<a[x].size();i++){
        if(a[x][i]==p)continue;
        ans+=siz[a[x][i]]*(mod+1-s*f[a[x][i]]%mod);
        ans%=mod;
        f[x]+=s*f[a[x][i]]%mod*f[a[x][i]];
        f[x]%=mod;
    }
    f[x]=(f[x]+1)%mod;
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
            f[i]=0;
            siz[i]=0;
        }
        for(int i=1;i<n;i++){
            int u=read(),v=read();
            a[u].push_back(v);
            a[v].push_back(u);
        }
        dfs(1,0);
        cout<<ans%mod<<endl;
    }
    return 0;
}
int read(){
    int ret=0,sg=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')sg=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        ret=ret*10+c-'0';
        c=getchar();
    }
    return ret*sg;
}
