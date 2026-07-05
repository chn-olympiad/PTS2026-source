#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=5005,mod=998244353;
ll T,n,cid;
ll siz[N],f[N][N],P[N],FP[N],iv[N];
vector<int>v[N];
inline ll power(ll x,ll y){
    ll res=1ll;
    while(y){
        if(y&1ll) res=res*x%mod;
        x=x*x%mod,y>>=1ll;}
    return res;}
ll inv(ll x){return power(x,mod-2);}
ll len,son[N],pre[N][N],suf[N][N],R[N],ans;
inline void add(ll &x,ll y){x=(x+y)%mod;}
void dfs1(int x,int fa){
    siz[x]=1;
    for(int to:v[x]) if(to!=fa){
        dfs1(to,x);
        add(ans,siz[to]);
        siz[x]+=siz[to];}
    len=0; for(int to:v[x]) if(to!=fa) son[++len]=to;
    if(len==0) f[x][1]=1;
    else{
        for(int i=1;i<=len;i++) R[i]=R[i-1]+siz[son[i]];
        pre[0][0]=1ll;
        for(int i=1,u;i<=len;i++){
            u=son[i];
            for(int j=0;j<=R[i];j++) pre[i][j]=0ll;
            for(int j=0;j<=R[i-1];j++)
                for(int p=1;p<=siz[u];p++)
                    add(pre[i][j+p],pre[i-1][j]*f[u][p]);
        }
        for(int j=0;j<=R[len];j++) suf[len][j]=iv[j];

        ll w;
        for(int i=len,u;i>=1;i--){
            u=son[i];
            for(int j=0;j<=R[i-1];j++) suf[i-1][j]=0ll;
            for(int j=0;j<=R[i-1];j++)
                for(int p=1;p<=siz[u];p++){
                    w=pre[i-1][j]*suf[i][j+p]%mod*f[u][p]%mod*p;
                    add(ans,-w*siz[u]);
                    add(f[x][p+1],w);
                    add(suf[i-1][j],suf[i][j+p]*f[u][p]);}
        }

        // printf("%d : ",x); for(int i=1;i<=len;i++) printf("%lld ",son[i]); printf("\n");
        // for(int i=0;i<=len;i++){
        //     for(int j=0;j<=R[i];j++) printf("%lld ",pre[i][j]);
        //     printf("\n");
        // }
        // for(int i=0;i<=len;i++){
        //     for(int j=0;j<=R[i];j++) printf("%lld ",suf[i][j]);
        //     printf("\n");
        // }
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    // freopen("recollector1.in","r",stdin);
    // freopen("recollector1.out","w",stdout);

    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    P[0]=1ll; for(ll i=1;i<=5000;i++) P[i]=P[i-1]*i%mod;
    FP[5000]=inv(P[5000]); for(ll i=5000;i>=1;i--) FP[i-1]=FP[i]*i%mod;
    for(ll i=1;i<=5000;i++) iv[i]=FP[i]*P[i-1]%mod;

    // for(ll i=1;i<=10;i++) printf("%lld ",iv[i]);
    // printf("\n");

    cin>>cid>>T;
    while(T--){
        memset(f,0,sizeof(f));
        cin>>n; ans=0;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x].push_back(y),v[y].push_back(x);}
        dfs1(1,0);
        cout<<((ans%mod+mod)%mod)<<'\n';
        for(int i=1;i<=n;i++) v[i].clear();
    }
    fflush(stdout);

    return 0;}



/*


cd recollector
g++ recollector.cpp -o recollector.exe -std=c++14 -O2
./recollector.exe

diff recollector7.out recollector7.ans -w


*/

