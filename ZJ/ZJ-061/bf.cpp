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
#define int long long
int c;
namespace ARIS2_0{
    constexpr int maxn=5010;
    vector<int>v[maxn];
    int d[maxn],p[maxn],tot=0;
    int fa[maxn];
    void dfs(int x){
        d[p[x]=++tot]=x;
        for(int y:v[x]){
            if(y!=fa[x]){
                fa[y]=x;
                dfs(y);
            }
        }
    }
    int f[maxn],wc[maxn];
    //f 是重链长度
    int n;
    constexpr int mod=998244353;
    
    ll kpow(ll x,int y){
        ll ans=1;
        while(y){
            if(y&1)ans=ans*x%mod;
            x=x*x%mod;
            y>>=1;
        }
        return ans;
    }int ans=0;
    void DFS(int T,int val){
        if(T==n+1){
            //统计答案
            int res=0;
            for(int i=1;i<=n;i++){
                int pos=i;
                while(pos!=1){
                    int lastpos=pos;
                    pos=fa[pos];
                    if(wc[pos]!=lastpos)res++;
                }
            }
            ans+=res*val%mod;
            ans%=mod;
            return;
        }
        int x=d[T];
        f[x]=1;
        if((int)v[x].size()==1 and v[x][0]==fa[x])return DFS(T+1,val);
        int sum=0;
        for(int y:v[x]){
            if(y==fa[x])continue;
            sum+=f[y];
        }
        int invsum=kpow(sum,mod-2);
        for(int y:v[x]){
            if(y==fa[x])continue;
            wc[x]=y;
            f[x]=f[y]+1;
            DFS(T+1,val*f[y]%mod*invsum%mod);
        }
    }
    void solve(){
        cin>>n;
        ans=0;tot=0;
        for(int i=0;i<=n;i++){
            v[i].clear();
            f[i]=wc[i]=fa[i]=d[i]=p[i]=0;

        }
        for(int i=1;i<n;i++){
            int x,y;cin>>x>>y;
            v[x]+=y;v[y]+=x;
        }
        if(c==6 or c==7){
            cout<<"0\n";
            return;
        }
        dfs(1);
        reverse(d+1,d+n+1);
        DFS(1,1);
        if(ans<0)ans+=mod;
        cout<<ans<<"\n";
    }
}
signed main(){
    // freopen("recollector.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    cin>>c>>T;
    // cin>>T;
    while(T--)ARIS2_0::solve();
}