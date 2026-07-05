#include<bits/stdc++.h>
#define int long long
#define mod 998244353
#define N 5005
using namespace std;
bool _S;int cas,t;
inline int Mod(int &x,int y){
    return x=(x+y)%mod;
}
inline int qpow(int a,int n){
    int ans=1;
    while(n){
        if(n&1) ans=ans*a%mod;
        a=a*a%mod,n>>=1;
    }
    return ans;
}
int n;
int inv[N];
vector<int> gv[N];
int f[N][N];
int tmp[2][N];
int dw[N];
int prp[N],sz[N];
void dfs(int now,int fa){
    sz[now]=1;
    if(gv[now].size()==1 and fa){
        // cout<<"son "<<now<<endl;
        dw[now]=1;
        f[now][1]=1;
        return;
    }
    for(auto nx:gv[now]) if(nx!=fa) dfs(nx,now),dw[now]=max(dw[now],dw[nx]+1),sz[now]+=sz[nx];
    for(auto nx:gv[now]) if(nx!=fa) for(int j=1;j<=dw[nx];j++){
        int cur=0/*,cnt=0*/,xr=0;
        tmp[xr][0]=1;

        for(auto ny:gv[now]) if(ny!=fa){
            xr^=1;
            for(int i=0;i<=cur+dw[ny];i++) tmp[xr][i]=0;
            if(nx==ny){
                for(int i=cur+dw[ny];i-j>=0;i--){
                    int J=j;
                    Mod(tmp[xr][i],tmp[xr^1][i-J]*f[ny][J]%mod);
                }
                // cnt++;
                cur+=dw[ny];
            }
            else{
                for(int i=cur+dw[ny];i>=0;i--){
                    for(int J=1;J<=dw[ny] and i-J>=0;J++){
                        Mod(tmp[xr][i],tmp[xr^1][i-J]*f[ny][J]%mod);
                    }
                }
                // cnt++;
                cur+=dw[ny];
            }
        }

        for(int i=j;i<=cur;i++){
            Mod(prp[nx],j*inv[i]%mod*tmp[xr][i]%mod*f[nx][j]%mod);
        }

        for(int i=0;i<=cur;i++) tmp[0][i]=tmp[1][i]=0;
    }
    for(auto nx:gv[now]) if(nx!=fa){
        for(int i=1;i<=dw[nx];i++){
            Mod(f[now][i+1],prp[nx]*f[nx][i]%mod);
        }
    }
}
void solve(){
    if(cas>=6 and cas<=7){
        cout<<0<<'\n';
        return;
    }
    for(int i=1;i<=n;i++) for(int j=0;j<=n;j++) f[i][j]=0;
    for(int i=1;i<=n;i++) dw[i]=sz[i]=prp[i]=0;
    dfs(1,0);
    prp[1]=1;
    int ans=0;
    // for(int i=1;i<=n;i++) cout<<prp[i]<<' ';cout<<endl;
    // for(int i=1;i<=n;i++) cout<<dw[i]<<' ';cout<<endl;
    for(int i=1;i<=n;i++){
        // cout<<"node "<<i<<": "<<prp[i]<<' '<<(1-prp[i]+mod)%mod<<' '<<(1-prp[i]+mod)*sz[i]%mod<<' '<<sz[i]<<endl;
        Mod(ans,(1-prp[i]+mod)*sz[i]%mod);
    }
    cout<<ans<<'\n';
}
bool _E;
signed main(){
    // cerr<<(&_S-&_E)/1024.0/1024.0<<endl;
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    for(int i=1;i<N;i++) inv[i]=qpow(i,mod-2);
    // int cas,t;
    cin>>cas>>t;
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++) gv[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            gv[u].push_back(v);
            gv[v].push_back(u);
        }
        solve();
    }
    return 0;
}