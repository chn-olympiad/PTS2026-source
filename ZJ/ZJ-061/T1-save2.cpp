//Believe Yourself.
//You Can Do It.
//You Can Win It.
//Win@2026SX_Day1#AK!
//ZJOI2026,Go!
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" ";
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n";
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
namespace ARIS2_0{
    constexpr int maxn=5020,mod=998244353;
    ll f[maxn][maxn];
    ll g[maxn];
    vector<int>v[maxn];
    int fa[maxn],d[maxn],p[maxn],tot=0;
    int size[maxn];
    void clear(int n){
        for(int i=0;i<=n+10;i++){
            v[i].clear();
            fa[i]=0;
            g[i]=0;
            d[i]=p[i]=0;
            size[i]=0;
        }
        tot=0;
        for(int i=0;i<=n+10;i++){
            for(int j=0;j<=n+10;j++){
                f[i][j]=0;
            }
        }
    }
    ll kpow(ll x,int y){
        ll ans=1;
        while(y){
            if(y&1)ans=ans*x%mod;
            x=x*x%mod;
            y>>=1;
        }
        return ans;
    }
    void dfs(int x){
        d[p[x]=++tot]=x;
        size[x]=1;
        int cnt=0;
        ll sum=0;
        for(int y:v[x]){
            if(y!=fa[x]){
                fa[y]=x;
                cnt++;
                dfs(y);
                sum=(sum+g[y])%mod;
                /*if(x==2){
                    debug1(y);debug2(g[y]);
                }*/
                size[x]+=size[y];
            }
        }
        ll invsum=kpow(sum,mod-2);
        for(int y:v[x]){
            if(y!=fa[x]){
                // debug2(p[y]);
                for(int T=p[y];T<=p[y]+size[y]-1;T++){
                    //考虑所有 y 子树内节点 pos
                    //f[x][pos]
                    //如果选择 y 为重儿子那么没有变化
                    //否则 +1
                    //求出儿子 y 作为重儿子的概率
                    //这个概率和重链链长有关
                    //g[i] 表示 i 的重链链长的期望吧
                    //想想，这个真的能这样简单相乘m？Yes.
                    //y 为重 l 的概率 g[y]/sum 不改变
                    //1-(g[y]/sum) +1
                    int pos=d[T];
                    // debug1(p[y]);debug2(p[y]+size[y]-1);
                    f[x][pos]=(f[y][pos]*g[y]+(f[y][pos]+1)*(sum-g[y]))%mod*invsum%mod;
                }
                //g?重链期望长度
                //选择 y:g[y]/sum,g[y]+1
                g[x]=(g[x]+g[y]*invsum%mod*(g[y]+1))%mod;
            }
        }
        if(!cnt){
            //叶子节点
            g[x]=1;
            return;
        }

    }
    void solve(){
        int n;cin>>n;
        clear(n);
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x]+=y;
            v[y]+=x;
        }
        if(n==1){
            cout<<"0\n";
            return;
        }
        dfs(1);
        ll ans=0;
        for(int i=1;i<=n;i++)ans=(ans+f[1][i])%mod;
        if(ans<0)ans+=mod;
        // debug1(g[2]);debug2(5ll*kpow(2ll,mod-2)%mod);
        // debug1(f[2][4]);debug1(f[2][5]);debug2(g[2]);
        cout<<ans<<"\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1,c;
    cin>>c>>T;
    while(T--)ARIS2_0::solve();
}