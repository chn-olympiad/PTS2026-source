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
    constexpr int maxn=6020,mod=998244353;
    ll f[maxn][maxn];
    ll g[maxn][maxn],poly1[maxn],poly2[maxn],poly4[maxn],finv[maxn];
    vector<int>v[maxn];
    int fa[maxn],d[maxn],p[maxn],tot=0;
    int size[maxn],mdep[maxn];
    ll sum[maxn];
    ll kpow(ll x,int y){
        ll ans=1;
        while(y){
            if(y&1)ans=ans*x%mod;
            x=x*x%mod;
            y>>=1;
        }
        return ans;
    }
    /*inline void frac(ll x){
        if(x<0)x+=mod;
        for(int i=0;i<=100;i++){
            for(int j=1;j<=100;j++){
                if(((1ll*i*kpow(j,mod-2))%mod)==x){
                    debug1(i);debug2(j);
                    return;
                }
            }
        }
        debug2("NO FIND");
    }*/
    void clear(int n){
        for(int i=0;i<=n+20;i++){
            v[i].clear();
            fa[i]=0;
            d[i]=p[i]=0;
            size[i]=0;
            sum[i]=0;
            mdep[i]=0;
        }
        tot=0;
        for(int i=0;i<=n+20;i++){
            for(int j=0;j<=n+20;j++){
                f[i][j]=0;
                g[i][j]=0;
            }
        }
        for(int i=0;i<=n+20;i++){
            poly1[i]=poly2[i]=poly4[i]=0;
            finv[i]=0;
        }
    }
    int n;
    void merge(ll *poly3,int len1,int len2){
        for(int i=0;i<=len1;i++){
            poly2[i]=poly1[i];
        }
        for(int i=0;i<=len1+len2;i++){
            poly1[i]=0;
        }
        for(int i=0;i<=len1;i++){
            for(int j=0;j<=len2;j++){
                poly1[i+j]=(poly1[i+j]+poly2[i]*poly3[j])%mod;
            }
        }
    }
    void nit(ll *poly3,int len1,int len2){
        //计算 poly2=poly4/poly3
        while(!poly3[len2])len2--;
        for(int i=0;i<=len2;i++)finv[i]=kpow(poly3[i],mod-2);
        for(int i=0;i<=len1;i++)poly2[i]=0;
        for(int i=0;i<=len1;i++)poly4[i]=poly1[i];
        for(int i=len1;i>=len2;i--){
            poly2[i-len2]=poly4[i]*finv[len2]%mod;
            for(int j=0;j<=len2;j++){
                poly4[i-j]=(poly4[i-j]-poly2[i-len2]*poly3[len2-j])%mod;
            }
        }
        for(int i=0;i<=len1;i++)assert(!poly4[i]);
    }
    void dfs(int x){
        d[p[x]=++tot]=x;
        size[x]=1;
        int cnt=0;
        // ll tsum=0;
        for(int y:v[x]){
            if(y!=fa[x]){
                fa[y]=x;
                cnt++;
                dfs(y);
                for(int i=0;i<=size[y];i++){
                    sum[y]=(sum[y]+i*g[y][i])%mod;
                }
                
                // tsum=(tsum+sum[y])%mod;
                /*if(x==2){
                    debug1(y);debug2(g[y]);
                }*/
                size[x]+=size[y];
            }
        }
        for(int i=0;i<=n;i++)poly1[i]=poly2[i]=0;
        poly1[0]=1;
        mdep[x]=1;
        for(int y:v[x]){
            if(y!=fa[x]){
                merge(g[y],mdep[x],mdep[y]);
                /*if(x==2){
                    debug2(y);
                    for(int i=0;i<=mdep[y];i++){
                        debug1(g[y][i]);
                    }
                    debug2("");
                }*/
                mdep[x]+=mdep[y];
                /*if(x==2){
                    debug2("@");
                    debug2(mdep[5]);
                }*/
            }
        }
        /*if(x==5){
            debug2("%");
            debug2(mdep[5]);
        }*/
        for(int y:v[x]){
            if(y!=fa[x]){
                //求出儿子 y 作为重儿子的概率
                //这个概率和重链链长有关
                //g[i][j] 表示 i 的重链链长为 j 的期望
                //想一想这个样子怎么算概率
                //相当于 p_x/(p_1+p_2+...+p_x) 的期望
                ll psum=0;
                /*if(x==1 and y==2){
                    for(int i=1;i<=mdep[x];i++){
                        debug1(poly1[i]);
                    }
                    debug2("");
                }*/
                /*for(int i=0;i<=mdep[y];i++){
                    debug1(g[y][i]);
                }
                debug2("");*/
                nit(g[y],mdep[x],mdep[y]);
                /*if(y==2){
                    for(int i=0;i<=mdep[x];i++){
                        debug1(poly1[i]);
                    }
                    debug2("");
                    for(int i=0;i<=mdep[x];i++){
                        debug1(g[y][i]);
                    }
                    debug2("");
                    for(int i=0;i<=mdep[x];i++){
                        debug1(poly2[i]);
                    }
                    debug2("");
                }*/
                // ll god=0;
                for(int i=0;i<=mdep[y];i++){
                    for(int j=0;j<=mdep[x];j++){
                        /*if(x==1 and y==2){
                            if(g[y][i] and poly2[j]){
                                debug1(i);debug1(j);
                                debug1(g[y][i]);debug2(poly2[j]);
                            }
                        }*/
                        psum=(psum+i*kpow(j+i,mod-2)%mod*g[y][i]%mod*poly2[j])%mod;
                        // god=(god+g[y][i]*poly2[j])%mod;
                    }
                }
                // assert(god==1);
                /*if(x==1){
                    debug1(x);debug2(y);
                    debug2(psum);frac(psum);
                }*/
                for(int T=p[y];T<=p[y]+size[y]-1;T++){
                    //考虑所有 y 子树内节点 pos
                    //f[x][pos]
                    //如果选择 y 为重儿子，psum 概率，那么没有变化
                    //否则 +1
                    int pos=d[T];
                    // debug1(p[y]);debug2(p[y]+size[y]-1);
                    f[x][pos]=(f[y][pos]*psum+(f[y][pos]+1)*(1-psum))%mod;
                }
                //g 的更新，重链长度期望为 i 的概率
                //重链长度会贡献上 g[y] 整体下标 +1 再 *psum
                
                for(int i=2;i<=n;i++){
                    g[x][i]=(g[x][i]+g[y][i-1]*psum)%mod;
                }
            }
        }
        /*for(int i=1;i<=10;i++){
            if(x==2){
                debug1(g[x][i]);
            }
        }
        debug2("");*/
        if(!cnt){
            //叶子节点
            mdep[x]=1;
            g[x][1]=1;
            return;
        }

    }
    void solve(){
        cin>>n;
        clear(n);
        bool SP=1;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x]+=y;
            v[y]+=x;
            SP=SP and (x==i) and (y==(i+1));
        }
        if(n==1){
            cout<<"0\n";
            return;
        }
        if(SP){
            cout<<"0\n";
            return;
        }
        dfs(1);
        ll ans=0;
        for(int i=1;i<=n;i++){
            ans=(ans+f[1][i])%mod;
            // debug2(i);
            // frac(f[1][i]);
        }
        if(ans<0)ans+=mod;
        // debug1(g[2]);debug2(5ll*kpow(2ll,mod-2)%mod);
        // debug1(f[2][4]);debug1(f[2][5]);debug2(g[2]);
        cout<<ans<<"\n";
    }
}
signed main(){
    // freopen("recollector.in","r",stdin);
    // freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1,c;
    cin>>c>>T;
    while(T--)ARIS2_0::solve();
}
/*
2.5h，T1 0pts.
有一瞬间感觉世界并不是那么真实。
Kill Me.

11:36,终于过小阳历了。
11:41,WA on recollector2.in。
What Can I Say.
ARIS2_0,Out!
*/