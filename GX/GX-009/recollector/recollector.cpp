#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
#define qwq Ff472130
#define ll long long
#define f(i,l,r) for (int i=l;i<=r;i++)
#define F(i,r,l) for (int i=r;i>=l;i--)
const int N=5000+10;
const int inf=1e9+10;
const int mod=998244353;
inline void add(int &x,int y){x+=((x+y>=mod)?(y-mod):y);}

inline void read(int &x) {
    x=0;
    char ch=getchar();
    while (ch<48) ch=getchar();
    while (ch>=48) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
}

inline ll qpow(ll a,int b) {
    ll res=1;
    while (b) {
        if (b&1) res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}

const int N0=2e4+10;
ll inv[N0];
inline void init(int n) {
    inv[0]=1;
    f(i,1,n) inv[i]=qpow(i,mod-2);
}

int n,ans;

struct Code1 {
    int siz[N];
    vector<int> e[N];

    int dp[N][N],son[N];
    int sum[N0],tmp[N0];
    int p[N][N];

    inline void clear() {
        f(i,0,n) {
            f(j,0,n) dp[i][j]=p[i][j]=0;
            son[i]=siz[i]=sum[i]=tmp[i]=0;
            e[i].clear();
        }
        ans=0;
    }

    inline void dfs(int now,int fa) {
        siz[now]=1;
        int sons=0;
        if (e[now].size()==1&&fa) dp[now][1]=1;
        for (int v:e[now]) {
            if (v==fa) continue;
            dfs(v,now);
            sons++;
            siz[now]+=siz[v];
        }
    //    printf("dfs:%d\n",now);
    //    f(i,1,siz[now]) printf("%d ",sum[now][i]);
    //    putchar(10);
        for (int x:e[now]) {
            sum[0]=1;
            f(i,1,siz[now]) sum[i]=0;
            int r_sum=0;
            for (int v:e[now]) if (v!=x&&v!=fa) {
                f(i,0,siz[now]) {
                    tmp[i]=sum[i];
                    sum[i]=0;
                }
                f(i,0,r_sum) f(j,1,siz[v])
                    add(sum[i+j],1ll*tmp[i]*dp[v][j]%mod);
                r_sum+=siz[v];
            }
            f(s,sons-1,r_sum) f(i,1,siz[x]) {
                int res=inv[s+i]*i%mod*dp[x][i]%mod*sum[s]%mod;
                add(dp[now][i+1],res);
                add(son[x],res);
            }
        }
    }

    inline void c_ans(int now,int fa,int dis) {
        if (fa) {
            const ll c1=son[now],c0=(mod+1-son[now])%mod;
            f(i,0,dis) {
                add(p[now][i],p[fa][i]*c1%mod);
                if (i) add(p[now][i],p[fa][i-1]*c0%mod);
                add(ans,1ll*p[now][i]*i%mod);
            }
        }
    ////    printf("c_ans:%d\n",now);
    ////    f(i,0,dis) printf("p[%d][%d]=%d\n",now,i,p[now][i]);
        for (int v:e[now]) if (v!=fa) c_ans(v,now,dis+1);
    }

    inline void solve() {
        read(n);
        f(i,2,n) {
            int u,v;read(u);read(v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
    //    f(i,1,n) {
    //        f(j,1,siz[i]) printf("dp[%d][%d]=%d\n",i,j,dp[i][j]);
    //        putchar(10);
    //    }
    //    f(i,1,n) printf("son[%d]=%d\n",i,son[i]);
    //    putchar(10);
        p[1][0]=1;
        c_ans(1,0,0);
        printf("%d\n",ans);
        clear();
    }
}tmp1;

int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init(N0-1);
    int C,T;
    read(C);read(T);
    while (T--) tmp1.solve();
    return 0;
}

/*
update:8:53
9.27 done
10.30 jia le T-T
12.43 n^3 (?
*/


//int dp[N][N],son[N];
//int sum[N][N],tmp[N][N];
//
//inline void dfs(int now,int fa) {
//    siz[now]=1;
//    if (e[now].size()==1&&fa) dp[now][1]=1;
//    sum[now][0]=1;
//    for (int v:e[now]) {
//        if (v==fa) continue;
//        dfs(v,now);
//        f(i,0,siz[now]) {
//            tmp[now][i]=sum[now][i];
//            sum[now][i]=0;
//        }
//        f(i,0,siz[now]) f(j,1,siz[v])
//            add(sum[now][i+j],1ll*tmp[now][i]*dp[v][j]%mod);
//        siz[now]+=siz[v];
//    }
//    printf("dfs:%d\n",now);
//    f(i,1,siz[now]) printf("%d ",sum[now][i]);
//    putchar(10);
//    f(s,1,siz[now]) {
//        const ll val=inv[s]*sum[now][s]%mod;
//        for (int v:e[now]) {
//            if (v==fa) continue;
//            const int R=min(s,siz[v]);
//            f(i,1,R) {
//                printf("dp[%d][%d]<-dp[%d][%d]*%d*%d\n",now,i,v,i,i,val);
//                add(dp[now][i+1],dp[v][i]*i*val%mod);
//                add(son[v],dp[v][i]*i%mod*val%mod);
//            }
//        }
//    }
//}
//
//int p[N][N];
//inline void c_ans(int now,int fa,int dis) {
//    if (fa) {
//        const ll c1=son[now],c0=(mod+1-son[now])%mod;
//        f(i,0,dis) {
//            add(p[now][i],p[fa][i]*c1%mod);
//            if (i) add(p[now][i],p[fa][i-1]*c0%mod);
//            add(ans,1ll*p[now][i]*i%mod);
//        }
//    }
//    printf("c_ans:%d\n",now);
//    f(i,0,dis) printf("p[%d][%d]=%d\n",now,i,p[now][i]);
//    for (int v:e[now]) if (v!=fa) c_ans(v,now,dis+1);
//}
