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
    int fa[maxn];
    vector<int>p[maxn];
    bool leaf[maxn];
    void clear(int n){
        for(int i=0;i<=n+10;i++){
            v[i].clear();
            fa[i]=0;
            p[i].clear();
            g[i]=0;
            leaf[i]=0;
        }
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
    void merge(vector<int>&pa,vector<int>&pb){
        if(pa.size()<pb.size())swap(pa,pb);
        for(int pos:pb)pa+=pos;
        pb.clear();
        pb.shrink_to_fit();
    }
    void dfs(int x){
        int cnt=0;
        ll sum=0;
        for(int y:v[x]){
            if(y!=fa[x]){
                fa[y]=x;
                cnt++;
                dfs(y);
                sum=(sum+g[y])%mod;
            }
        }
        ll invsum=kpow(sum,mod-2);
        for(int y:v[x]){
            if(y!=fa[x]){
                for(int pos:p[y]){
                    //考虑所有叶子节点 pos
                    //f[x][pos]
                    //如果选择 y 为重儿子那么没有变化
                    //否则 +1
                    //求出儿子 y 作为重儿子的概率
                    //这个概率和重链链长有关
                    //g[i] 表示 i 的重链链长的期望吧
                    //想想，这个真的能这样简单相乘m？Yes.
                    //y 为重 l 的概率 g[y]/sum 不改变
                    //1-(g[y]/sum) +1
                    f[x][pos]=(f[y][pos]*g[y]+(f[y][pos]+1)*(sum-g[y]))%mod*invsum%mod;
                }
                //g?重链期望长度
                //选择 y:g[y]/sum,g[y]+1
                g[x]=(g[x]+g[y]*invsum%mod*(g[y]+1))%mod;
                //要考虑更新 p 和 g
                merge(p[x],p[y]);
            }
        }
        if(!cnt){
            //叶子节点
            p[x]+=x;
            g[x]=1;
            leaf[x]=1;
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
        for(int pos:p[1])ans=(ans+f[1][pos])%mod;
        if(ans<0)ans+=mod;
        debug1(f[2][4]);debug1(f[2][5]);debug2(g[2]);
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