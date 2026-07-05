#include<bits/stdc++.h>
using namespace std;

const int P=998244353;
using ll=long long;
template<class T>
T power(T a,int b){
    T r=1;
    while(b){
        if(b&1)r*=a;
        a*=a;
        b>>=1;
    }
    return r;
}
struct mint{
    unsigned int x;
    mint()=default;
    mint(ll y){x=y%P;}
    mint&operator+=(mint a){x+=a.x;if(x>=P)x-=P;return*this;}
    mint&operator*=(mint a){x=(ll)x*a.x%P;return*this;}
    mint&operator/=(mint a){*this*=power(a,P-2);return*this;}
    friend mint operator+(mint a,mint b){a+=b;return a;}
    friend mint operator*(mint a,mint b){a*=b;return a;}
    friend mint operator/(mint a,mint b){a/=b;return a;}
    friend istream&operator>>(istream&is,mint&x){ll t;is>>t;x=t;return is;}
    friend ostream&operator<<(ostream&os,mint x){return os<<x.x;}
};

const int N=5005,inf=1e9;

int n,sz[N],mxd[N],mnd[N],rsz[N],pls[N],ptt[N],nls[N],ntt[N];
vector<int>g[N];
mint ans,dp[N][N],f[N][N],nf[N][N],inv[N],tmp[N];

int calcnt=0;

void delfa(int u,int fa){
    if(fa)g[u].erase(find(g[u].begin(),g[u].end(),fa));
    for(int v:g[u])delfa(v,u);
}

void retri(int u){
    rsz[u]=1;
    while(g[u].size()==1){
        int v=g[u][0];
        rsz[u]++;
        g[u]=g[v];
    }
    sz[u]=rsz[u];
    for(int v:g[u]){
        retri(v);
        sz[u]+=sz[v];
    }
}

void dfs(int u){
    mxd[u]=rsz[u];
    // cerr<<"rsz["<<u<<"]="<<rsz[u]<<endl;
    // cerr<<"sz["<<u<<"]="<<sz[u]<<endl;
    mnd[u]=inf;
    int soncnt=0;
    for(int v:g[u]){
        // cerr<<u<<"->"<<v<<endl;
        dfs(v);
        soncnt++;
        mxd[u]=max(mxd[u],mxd[v]+rsz[u]);
        mnd[u]=min(mnd[u],mnd[v]+rsz[u]);
    }
    if(soncnt==0){mnd[u]=rsz[u],dp[u][rsz[u]]=1;return;}
    int tot=0,ls=0,mxv=0,mnv=inf;
    g[u].insert(g[u].begin(),0);
    g[u].push_back(0);
    for(int v:g[u])memset(f[v],0,sizeof(f[v])),memset(nf[v],0,sizeof(nf[v]));
    pls[0]=ptt[0]=nls[0]=ntt[0]=0;
    f[0][0]=nf[0][0]=1;
    for(int i=1;i<g[u].size()-1;i++){
        int v=g[u][i],lst=g[u][i-1];
        for(int q=ls;q<=tot;q++)
            for(int x=mnd[v];x<=mxd[v];x++)
                f[v][q+x]+=f[lst][q]*dp[v][x];
        ls+=mnd[v];
        tot+=mxd[v];
        pls[v]=ls;
        ptt[v]=tot;
        mxv=max(mxv,mxd[v]);
        mnv=min(mnv,mnd[v]);
    }
    tot=ls=mxv=0,mnv=inf;
    for(int i=g[u].size()-2;i>=1;i--){
        int v=g[u][i],lst=g[u][i+1];
        for(int q=ls;q<=tot;q++)
            for(int x=mnd[v];x<=mxd[v];x++)
                nf[v][q+x]+=nf[lst][q]*dp[v][x];
        ls+=mnd[v];
        tot+=mxd[v];
        nls[v]=ls;
        ntt[v]=tot;
        mxv=max(mxv,mxd[v]);
        mnv=min(mnv,mnd[v]);
    }
    for(int i=1;i<g[u].size()-1;i++){
        int v=g[u][i],prv=g[u][i-1],nxt=g[u][i+1];
        for(int i=pls[prv]+nls[nxt];i<=ptt[prv]+ntt[nxt];i++)tmp[i]=0;
        // calcnt+=(ptt[prv]-pls[prv]+1)*(ntt[nxt]-nls[nxt]+1);
        for(int lf=pls[prv];lf<=ptt[prv];lf++)
            for(int rf=nls[nxt];rf<=ntt[nxt];rf++)
                tmp[lf+rf]+=f[prv][lf]*nf[nxt][rf];
        // calcnt+=(mxd[u]-mnd[u]+1)*(ptt[prv]+ntt[nxt]-pls[prv]-nls[nxt]+1);

        for(int d=mnd[v];d<=mxd[v];d++){
            for(int j=pls[prv]+nls[nxt];j<=ptt[prv]+ntt[nxt];j++){
                if(tmp[j].x==0)continue;
                // calcnt++;
                mint val=tmp[j]*dp[v][d]*inv[j+d]*d;
                ans+=val*(sz[u]-rsz[u]-sz[v]);
                dp[u][d+rsz[u]]+=val;
            }
            // cerr<<"dp["<<u<<"]["<<d<<"]="<<dp[u][d]<<endl;
        }
    }
}

void solve(){
    cin>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    delfa(1,0);
    retri(1);
    memset(dp,0,sizeof(dp));
    ans=0;
    dfs(1);
    cout<<ans<<endl;
}

void clr(){
    // cerr<<"cnt="<<calcnt<<endl,calcnt=0;
    for(int i=1;i<=n;i++)g[i].clear(),mxd[i]=0,sz[i]=0;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    for(int i=1;i<N;i++)inv[i]=mint(1)/i;
    int c,T;
    cin>>c>>T;
    while(T--)solve(),clr();
    return 0;
}

/*
dp[u][d]

u root, mxlen=d, ans

dp[u][d] = (dp[v1][x1]+dp[v2][x2]+..+sz[u]-sz[vt])*prob
how much probability to have d as the mxlen?
we must have some x[vt]+1=d and choose that x[vt]
so the prob is (sum x[vt]) / (sum x[i])

we have f[p][q][0/1] that consider first few subtrees and the sum of x[] is q and exist/not vt

then dp[u][d]<==(f[q][1]+sz[u])*(d-1)/q

there's a problem: we should iterate all possible d
anyway first implement it
*/