#include<bits/stdc++.h>
using namespace std;
constexpr int N=5e3+7;
int T,n,id;
int ls[N],nx[N<<1],to[N<<1],cnt,siz[N];
using ll=long long;
constexpr ll mod=998244353;
int f[N][N],cf[N][N];
ll inv[N],g[N][N],gtmp[N][N],h[N],htmp[N],cg[N][N],cgtmp[N][N],ch[N],chtmp[N];
vector<int> len[N];
void dfs(int u,int fa){
    siz[u]=1;
    for(int i=ls[u];i;i=nx[i]){
        int v=to[i];
        if(v==fa) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    vector<int> pson;
    for(int i=ls[u];i;i=nx[i]){
        int v=to[i];
        if(v==fa) continue;
        pson.push_back(v);
    }
    if(pson.empty()){
        cf[u][1]=1;
        len[u].push_back(1);
        return ;
    }
    sort(pson.begin(),pson.end(),[](int a,int b){return len[a].back()<len[b].back();});
    vector<int> now;
    for(int &v:pson){
        if(v==fa) continue;
        if(len[u].empty()){
            for(int &j:len[v]){
                g[j][j]=(f[v][j]+(ll)cf[v][j]*(siz[u]-1-siz[v]))%mod;
                h[j]=f[v][j];
                ch[j]=cg[j][j]=cf[v][j];
            }
            len[u].swap(len[v]),now=len[u];
            continue;
        }
        for(int &j:now){
            htmp[j]=h[j],chtmp[j]=ch[j];
            h[j]=ch[j]=0;
        }
        for(int &j:now)for(int &k:len[u]){
            gtmp[j][k]=g[j][k];
            cgtmp[j][k]=cg[j][k];
            g[j][k]=cg[j][k]=0;
        }
        vector<int> nxt;
        for(int &j:now){
            for(int &k:len[u])if(cgtmp[j][k]>0)for(int &l:len[v]){
                (g[j+l][k]+=(cf[v][l]*gtmp[j][k]+f[v][l]*cgtmp[j][k])%mod*j%mod*inv[j+l])%=mod;
                (cg[j+l][k]+=cgtmp[j][k]*j%mod*inv[j+l]%mod*cf[v][l])%=mod;
            }
            if(chtmp[j]>0)for(int &l:len[v]){
                (h[j+l]+=htmp[j]*cf[v][l]+chtmp[j]*f[v][l])%=mod;
                (ch[j+l]+=cf[v][l]*chtmp[j])%=mod;
                (g[j+l][l]+=(htmp[j]*cf[v][l]+chtmp[j]*(f[v][l]+(ll)cf[v][l]*(siz[u]-1-siz[v])%mod))%mod*l%mod*inv[j+l])%=mod;
                (cg[j+l][l]+=chtmp[j]*l%mod*inv[j+l]%mod*cf[v][l])%=mod;
            }
            for(int &l:len[v]) nxt.push_back(j+l);
        }
        for(int &j:now) htmp[j]=chtmp[j]=0;
        for(int &j:now)for(int &k:len[u]) gtmp[j][k]=cgtmp[j][k]=0;
        sort(nxt.begin(),nxt.end());
        nxt.erase(unique(nxt.begin(),nxt.end()),nxt.end());
        now.swap(nxt);
        if(len[v].size()>len[u].size())
            len[u].swap(len[v]);
        for(int &j:len[v])
            len[u].push_back(j);
        len[v].clear();
        sort(len[u].begin(),len[u].end());
        len[u].erase(unique(len[u].begin(),len[u].end()),len[u].end());
    }
    for(int &j:now)for(int &k:len[u])if(g[j][k]!=-1){
        f[u][k+1]+=g[j][k];
        if(f[u][k+1]>mod) f[u][k+1]-=mod;
        cf[u][k+1]+=cg[j][k];
        if(cf[u][k+1]>mod) cf[u][k+1]-=mod;
        g[j][k]=cg[j][k]=0;
    }
    for(int &j:now) h[j]=ch[j]=0;
    vector<int> pre;
    pre.swap(len[u]);
    for(int &k:pre)if(cf[u][k+1]>0)
        len[u].push_back(k+1);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false),cin.tie(nullptr),cout.tie(nullptr);
    // cout<<(&ED-&ST)/1024.0/1024.0<<"\n";
    inv[0]=inv[1]=1;
    for(int i=2;i<N;++i) inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    cin>>id>>T;
    while(T--){
        cin>>n;
        for(int i=1;i<=n;++i) ls[i]=h[i]=ch[i]=0;
        cnt=0;
        for(int i=1;i<=n;++i)for(int j=1;j<=n;++j) g[i][j]=cg[i][j]=f[i][j]=cf[i][j]=0;
        for(int i=1,u,v;i<n;++i){
            cin>>u>>v;
            nx[++cnt]=ls[u],to[ls[u]=cnt]=v;
            nx[++cnt]=ls[v],to[ls[v]=cnt]=u;
        }
        dfs(1,0);
        ll ans=0;
        for(int k:len[1]) ans+=f[1][k];
        len[1].clear();
        cout<<(ans%mod)<<"\n";
    }
    return 0;
}