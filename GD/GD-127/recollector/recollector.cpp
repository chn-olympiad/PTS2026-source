#include<iostream>
#include<vector>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=5e3+10,mod=998244353;
// int st;
int c,T,n,ret,res[N],dep[N][N],mxd[N],mnd[N],sz[N],msk,inv[N];
int pfx[N][N],sfx[N][N],tdp[N],pfs[N],sfs[N],lpf[N],lsf[N];
vector<int> road[N];
// int ed;
inline int adm(int x,int y){
    return (x+y>=mod?x+y-mod:x+y);
}
void dfs1(int x,int f){
    vector<int> tmp;
    sz[x]=1;
    mxd[x]=0;
    mnd[x]=n+1;
    if(road[x].size()==(x!=1)){
        dep[x][1]=mxd[x]=mnd[x]=1;
        return;
    }
    for(auto& i:road[x]){
        if(i==f)continue;
        tmp.emplace_back(i);
        dfs1(i,x);
        mxd[x]=max(mxd[x],mxd[i]+1);
        mnd[x]=min(mnd[x],mnd[i]+1);
        sz[x]+=sz[i];
    }
    pfs[0]=lpf[0]=0;
    pfx[0][0]=1;
    for(int i=1;i<=tmp.size();i++){
        pfs[i]=pfs[i-1]+mxd[tmp[i-1]];
        lpf[i]=lpf[i-1]+mnd[tmp[i-1]];
        for(int j=lpf[i];j<=pfs[i];j++){
            pfx[i][j]=0;
            for(int l=max(mnd[tmp[i-1]],j-pfs[i-1]);l<=mxd[tmp[i-1]] and j-l>=lpf[i-1];l++){
                if(j-l>pfs[i-1])continue;
                pfx[i][j]=(pfx[i][j]+1ll*pfx[i-1][j-l]*dep[tmp[i-1]][l])%mod;
            }
        }
    }
    sfs[tmp.size()+1]=lsf[tmp.size()+1]=0;
    sfx[tmp.size()+1][0]=1;
    for(int i=tmp.size();i;i--){
        sfs[i]=sfs[i+1]+mxd[tmp[i-1]];
        lsf[i]=lsf[i+1]+mnd[tmp[i-1]];
        for(int j=lsf[i];j<=sfs[i];j++){
            sfx[i][j]=0;
            for(int l=max(mnd[tmp[i-1]],j-sfs[i+1]);l<=mxd[tmp[i-1]] and j-l>=lsf[i+1];l++){
                if(j-l>sfs[i+1])continue;
                sfx[i][j]=(sfx[i][j]+1ll*sfx[i+1][j-l]*dep[tmp[i-1]][l])%mod;
            }
        }
    }
    for(int i=1,ops,ops2;i<=tmp.size();i++){
        ops=pfs[i-1]+sfs[i+1];
        ops2=lpf[i-1]+lsf[i+1];
        memset(tdp,0,(ops+1)<<2);
        for(int j=lpf[i-1];j<=pfs[i-1];j++){
            if(!pfx[i-1][j])continue;
            for(int k=lsf[i+1];k<=sfs[i+1];k++){
                tdp[j+k]=(tdp[j+k]+1ll*pfx[i-1][j]*sfx[i+1][k])%mod;
            }
        }
        for(int j=1;j<=mxd[tmp[i-1]];j++){
            for(int k=ops2,tps;k<=ops;k++){
                tps=1ll*dep[tmp[i-1]][j]*tdp[k]%mod*j%mod*inv[j+k]%mod;
                res[tmp[i-1]]=adm(res[tmp[i-1]],tps);
                dep[x][j+1]=adm(dep[x][j+1],tps);
            }
        }
    }
}
void run(){
    ret=0;
    cin>>n;
    memset(res+1,0,n<<2);
    // memset(pfx,0,sizeof pfx);
    // memset(sfx,0,sizeof sfx);
    for(int i=1;i<=n;i++)road[i].clear(),memset(dep[i]+1,0,n<<2);
    for(int i=1,x,y;i<n;i++){
        cin>>x>>y;
        road[x].emplace_back(y);
        road[y].emplace_back(x);
        // cout<<i<<'\n';
    }
    dfs1(1,0);
    for(int i=2;i<=n;i++){
        // cout<<res[i]<<" \n"[i==n];
        ret=(ret+1ll*adm(1,mod-res[i])*sz[i])%mod;
    }
    // for(int i=1;i<=n;i++){
    //     cout<<i<<'\n';
    //     for(int j=0;j<=mxd[i];j++)cout<<dep[i][j]<<" \n"[j==mxd[i]];
    // }
    cout<<ret<<'\n';
}
int main(){
    // cerr<<(&st-&ed)<<'\n';
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);
    cin>>c>>T;
    // cout<<T<<'\n';
    inv[0]=inv[1]=1;
    for(int i=2;i<N;i++)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    while(T--)run();
    // cout<<"ok\n";
}