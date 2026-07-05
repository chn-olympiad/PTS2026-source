#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ala(a,b,c) (a)+(b),(a)+(c)+1
#define alv(a) (a).begin(),(a).end()
#define ms0(a) memset(a,0,sizeof a)
#define msp(a) memset(a,0x3f,sizeof a)
#define msn(a) memset(a,-1,sizeof a)
#define msd(a) memset(a,0xcf,sizeof a)
#define pii pair<int,int>
#define arr(x) array<int,x>
#define endl '\n'
#define ok cerr<<"OK"<<endl
#define yes cout<<"Yes"<<endl
#define no cout<<"No"<<endl
int Case=1;
const int mod=998244353;
const int inf=2147483647;
const double eps=1e-6;
const int N=5e2+17,M=1e5+17;
template<class t> inline void cmax(t&a,t b){a=b<a?a:b;}
template<class t> inline void cmin(t&a,t b){a=a<b?a:b;}
inline int qp(int a,int b,int p=mod){int res=1;while(b){if(b&1)res=1ll*res*a%p;a=1ll*a*a%p,b>>=1;}return res;}
int Cs;
int n;
int u,v,sz[N];
vector<int> e[N];
int dp[N][N],r,ans;
int inv[N];
arr(2) g[N],tmp[N];
int prob[N][N],np[N][N];
void dfs(int x,int p){
    sz[x]=0;
    for(int i:e[x]) if(i!=p) dfs(i,x);
    for(int i=1;i<=n;i++) g[i]={0,0};
    g[0]={1,0};
    int mxm=0;
    for(int i=1;i<=min(n,Cs);i++) for(int j=1;j<=n;j++) prob[i][j]=0;
    for(int i:e[x]) if(i!=p){
        for(int j=1;j<=n;j++) tmp[j]={0,0};
        cmax(mxm,sz[i]);
        ms0(np);
        for(int j=0;j<=sz[x];j++){
            for(int k=1;k<=sz[i];k++){
                long long n0=(tmp[j+k][0]+1ll*g[j][0]*dp[i][k])%mod;
                long long n1=(tmp[j+k][1]+1ll*g[j][1]*dp[i][k]
                +1ll*g[j][0]*dp[i][k]%mod*k%mod*sz[i])%mod;
                tmp[j+k]={(int)n0,(int)n1};
                for(int l=1;l<=mxm;l++){
                    long long n2=(np[l][j+k]+1ll*prob[l][j]*dp[i][k]
                    +1ll*g[j][0]*dp[i][k]%mod*(k==l)*k)%mod;
                    np[l][j+k]=n2;
                }
            }
        }
        memcpy(prob,np,sizeof prob);
        memcpy(g,tmp,sizeof g);
        sz[x]+=sz[i];
    }
    r+=sz[x];
    sz[x]++;
    for(int i=1;i<=sz[x];i++) (ans+=1ll*g[i][1]*inv[i]%mod)%=mod;
    for(int i=1;i<=sz[x];i++) dp[x][i]=0;
    if(sz[x]==1) return dp[x][1]=1,void();
    for(int i=1;i<=mxm;i++) for(int j=1;j<=sz[x];j++) (dp[x][i+1]+=1ll*prob[i][j]*inv[j]%mod)%=mod;
}

void Main(){

    cin>>n,ans=r=0;
    for(int i=1;i<=n;i++) e[i].clear();
    for(int i=1;i<n;i++) cin>>u>>v,e[u].push_back(v),e[v].push_back(u);
    dfs(1,0);
    cout<<(r-ans+mod)%mod<<endl;

    return;
}
string RdFile="recollector";
signed main(){
    freopen((RdFile+".in").c_str(),"r",stdin);
    freopen((RdFile+".out").c_str(),"w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>Cs>>Case;
    if(Cs>=11) Cs=100;
    else Cs=inf;
    for(int i=1;i<N;i++) inv[i]=qp(i,mod-2);
    while(Case--) Main();
    return 0;
}