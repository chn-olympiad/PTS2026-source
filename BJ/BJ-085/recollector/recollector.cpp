#include <bits/stdc++.h>
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define me(a,b) memset(a,b,sizeof(a))
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define int long long
#define ull unsigned long long
#define db double
#define ldb long double
#define pii pair<int,int>
using namespace std;
constexpr int N=5005,P=998244353;
vector<int> g[N];
int C,T,n,ans;
int siz[N],ch[N],t[N],deg[N];
int dp[N][N],s[N][N];
int ksm(int x,int y){
    if(x<=1) return x;
    int res=1;
    while(y){
        if(y&1) (res*=x)%=P;
        y>>=1,(x*=x)%=P;
    }
    return res;
}
void dfs(int u,int pre){
    siz[u]=ch[u]=1;
    if(!(g[u].size()-bool(pre))){
        dp[u][1]=1;
        return;
    }
    int sz=0;
    for(int v:g[u]){
        if(v==pre) continue;
        dfs(v,u);
        siz[u]+=siz[v];
        sz+=ch[v];
        ch[u]=max(ch[u],ch[v]+1);
    }
    t[0]=1;
    rept(i,1,sz) t[i]=0;
    for(int v:g[u]){
        if(v==pre) continue;
        rept(i,0,sz){
            s[v][i]=t[i];
        }
        pert(i,sz,0){
            int sum=0;
            rept(j,1,min(ch[v],i)){
                (sum+=t[i-j]*dp[v][j])%=P;
            }
            t[i]=sum;
        }
    }
    t[0]=1;
    rept(i,1,sz) t[i]=0;
    pert(i,g[u].size()-1,0){
        int v=g[u][i];
        if(v==pre) continue;
        pert(i,sz,0){
            int sum=0;
            rept(j,0,min(sz,i)){
                (sum+=s[v][i-j]*t[j])%=P;
            }
            s[v][i]=sum;
        }
        pert(i,sz,0){
            int sum=0;
            rept(j,1,min(ch[v],i)){
                (sum+=t[i-j]*dp[v][j])%=P;
            }
            t[i]=sum;
        }
    }
    for(int v:g[u]){
        if(v==pre) continue;
        int cur=0;
        rept(i,0,sz){
            rept(j,1,ch[v]){
                int p=dp[v][j]*s[v][i]%P*j%P;
                if(!p) continue;
                (p*=ksm(j+i,P-2))%=P;
                // printf("i=%d j=%d %d %d dp[%d][%d]+=%d\n",i,j,dp[v][j],s[v][i],u,j+1,p);
                (dp[u][j+1]+=p)%=P;
                (cur+=p)%=P;
            }
        }
        (ans+=siz[v]*(1-cur))%=P;
    }
    // cout<<"dfs "<<u<<endl;
}
void solve(){
    cin>>n;
    ans=0;
    rept(i,0,n){
        g[i].clear();
        rept(j,0,n) s[i][j]=dp[i][j]=0;
        t[i]=0;
        deg[i]=0;
    }
    rep(i,1,n){
        int u,v;cin>>u>>v;
        g[u].eb(v),g[v].eb(u);
        ++deg[u],++deg[v];
    }
    int cnt2=0;
    rept(i,1,n) cnt2+=deg[i]==2;
    if(n==1||cnt2==n-2){
        cout<<"0\n";
        return;
    }
    dfs(1,0);
//    printf("siz[1]=%d\n",siz[1]);
//    rept(u,1,n){
//        printf("Node %d :\n",u);
//        rept(i,0,siz[1]){
//            printf("%d ",dp[u][i]);
//        }
//        printf("\n");
//    }
    cout<<(ans+P)%P<<'\n';
}
signed main(){
    // freopen("recollector/recollector5.in","r",stdin);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    cin>>C>>T;
    while(T--) solve();
    return 0;
}


// do you hear the people sing
// singing the song of angry man
// it is the music of the people
// who will not be slaves again
// when the beating of your heart
// echos the beating of the drums
// there is a life about to start
// when tomorrow comes!

// will you join our crusade
// who will be strong and stand with me
// beyond the barricade is there
// a world you long to see
// then join in the fight
// that will give you the right to be free!
