#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
#define N 5010
const int mod=998244353;
void ad(int &x,int y){x=(x+y>=mod)?(x+y-mod):(x+y);}
void dl(int &x,int y){x=(x-y<0)?(x-y+mod):(x-y);}
int ksm(int a,int b){int t=1,y=a;while(b){if(b&1)t=t*y%mod;y=y*y%mod;b>>=1;}return t;}
int tc,T,n,siz[N],f[N][N],s[N][N],pre[N][N],tmp[N],tp[N],inv[N],del[N],ans[N],presiz[N];
vector<int>to[N];
void init(int x,int fa){
    siz[x]=1;
    if(fa)to[x].erase(find(to[x].begin(),to[x].end(),fa));
    for(int y:to[x]){if(y==fa)continue;init(y,x);siz[x]+=siz[y];}
}
void dfs(int x,int fa){
    rep(i,0,siz[x])tmp[i]=tp[i]=0;
    int nw=0;
    s[x][0]=1;
    for(int _=0;_<to[x].size();_++){
        int y=to[x][_];
        if(y==fa)continue;
        dfs(y,x);
    }
    for(int _=0;_<to[x].size();_++){
        int y=to[x][_];
        if(y==fa)continue;
        rep(i,0,nw){tmp[i]=s[x][i];s[x][i]=0;}
        rep(i,0,nw)rep(j,0,siz[y])ad(s[x][i+j],tmp[i]*f[y][j]%mod);
        nw+=siz[y];
        rep(i,0,nw)pre[_][i]=s[x][i];
        presiz[_]=nw;
    }
    rep(i,0,siz[x])s[x][i]=tmp[i]=tp[i]=0;
    s[x][0]=1;
    nw=0;
    for(int _=to[x].size()-1;_>=0;_--){
        int y=to[x][_];
        if(y==fa)continue;
        rep(i,0,siz[x])tmp[i]=0;
        if(_){
            rep(i,0,presiz[_-1]){
                rep(j,0,nw){
                    ad(tmp[i+j],pre[_-1][i]*s[x][j]%mod);
                }
            }
        }
        else{
            rep(j,0,nw)tmp[j]=s[x][j];
        }
        rep(i,0,siz[y]){
            rep(j,0,siz[x]-siz[y]){
                ad(f[x][i+1],f[y][i]*i%mod*inv[i+j]%mod*tmp[j]%mod);
                ad(del[y],f[y][i]*i%mod*inv[i+j]%mod*tmp[j]%mod);
            }
        }
        rep(i,0,nw){tmp[i]=s[x][i];s[x][i]=0;}
        rep(i,0,nw)rep(j,0,siz[y])ad(s[x][i+j],tmp[i]*f[y][j]%mod);
        nw+=siz[y];
    }
    if(siz[x]==1){f[x][1]=1;}
}
void calc(int x,int fa){
    if(x!=1)ad(ans[x],1),dl(ans[x],del[x]);
    for(int y:to[x]){
        if(y==fa)continue;
        ans[y]=ans[x];calc(y,x);
    }
}
void solve(){
    cin>>n;
    rep(i,1,n){
        siz[i]=del[i]=0;
        to[i].clear();
        rep(j,0,n)f[i][j]=s[i][j]=0;
    }
    rep(i,1,n-1){int u,v;cin>>u>>v;to[u].push_back(v);to[v].push_back(u);}
    init(1,0);dfs(1,0);calc(1,0);
    int Ans=0;
    rep(i,1,n)ad(Ans,ans[i]);
    cout<<Ans<<'\n';
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    rep(i,0,5000)inv[i]=ksm(i,mod-2);
    cin>>tc>>T;
    while(T--)solve();
    return 0;
}