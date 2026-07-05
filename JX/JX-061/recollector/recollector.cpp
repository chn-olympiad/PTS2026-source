#include<bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,k,n) for (int i=k;i<=n;i++)
#define R(i,k,n) for (int i=k;i>=n;i--)
#define mpr make_pair
#define db long double
#define ins insert
#define pu push_back
#define mes(a,b) memset(a,b,sizeof a)
const int N=5e3+10;
const int inf=1e18;
const int mod=998244353;
const db eps=1e-9;
//NOI 2026 JXOI RP++!!!
//GIVE ME E!!!
//A36558021
int dp[N][N];
int f[N][N],g[N][N];
vector<int>T[N];
vector<int>son[N];
int a,b,n;
int res=0;
int sz[N];
int h[N];
int t;
int inv[N];
int q_pow(int a,int b){
    int ans=1;
    while (b){
        if (b&1) ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
inline void dfs(int u,int fa){
    sz[u]=1;
    F(i,0,(int)T[u].size()-1){
        int v=T[u][i];
        if (v==fa) continue;
        son[u].pu(v);
        dfs(v,u);
    }
    int szs=(int)son[u].size();
    if (!szs){
        dp[u][1]=1;
        return;
    }
    int op=1;
    F(i,0,(int)son[u].size()-1) op+=sz[son[u][i]];
    F(i,0,szs+1) F(j,0,op) f[i][j]=g[i][j]=0;
    f[0][0]=g[szs+1][0]=1;
    op=0;
    F(i,0,(int)son[u].size()-1){
        int v=son[u][i];
        F(j,op,sz[u]){
            F(k,0,sz[v]){
                f[i+1][j+k]+=f[i][j]*dp[v][k]%mod;
                f[i+1][j+k]%=mod;
            }
        }
        op++;
        sz[u]+=sz[v];
    }
    op=0;
    int now=1;
    R(i,(int)son[u].size()-1,0){
        int v=son[u][i];
        F(j,op,now){
            F(k,0,sz[v]){
                g[i+1][j+k]+=g[i+2][j]*dp[v][k]%mod;
                g[i+1][j+k]%=mod;
            }
        }
        op++;
        now+=sz[v];
    }
    now=1;
    op=0;
    F(i,0,(int)son[u].size()-1){
        int v=son[u][i];
        F(k,0,sz[u]-sz[v]) h[k]=0;
        F(k,op,now){
            F(j,max(0ll,szs-op-1),sz[u]-sz[v]-now+2){
                h[j+k]+=f[i][k]*g[i+2][j]%mod,h[j+k]%=mod;
            }
        }
        F(k,max(0ll,szs-1),sz[u]-sz[v]){
            F(j,0,sz[v]){
                if (k+j<=n && k+j){
                    res+=(sz[u]-sz[v]-1)*dp[v][j]%mod*h[k]%mod*j%mod*inv[(k+j)]%mod;
                    res%=mod;
                    dp[u][j+1]+=dp[v][j]*h[k]%mod*j%mod*inv[(k+j)]%mod;
                    dp[u][j+1]%=mod;
                } 
            }
        }
        now+=sz[v];
        op++;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
  //   t=1;
    cin>>t>>t;
    F(i,0,N-7) inv[i]=q_pow(i,mod-2);
    while (t--){
        cin>>n;
        //n=1500;
        F(i,1,n) T[i].clear(),son[i].clear();
        F(i,0,n) F(j,0,n) dp[i][j]=0;
        res=0;
        F(i,1,n-1){
            cin>>a>>b;
          // a=1;
          // b=i+1;
            T[a].pu(b);
            T[b].pu(a);
        }
        dfs(1,0);
        cout<<((res)%mod+mod)%mod<<'\n';
    }
    return 0;
}
/*
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/