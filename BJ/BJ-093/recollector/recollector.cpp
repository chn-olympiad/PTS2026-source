#include<bits/stdc++.h>
using namespace std; using LL=long long; using LD=long double;
#define f(i,a,b) for(int i=(a),E##i=(b);i<=E##i;++i)
#define fr(i,a,b) for(int i=(a),E##i=(b);i>=E##i;--i)
#define fu(i,a,b) for(int i=(a),E##i=(b);i<E##i;++i)
constexpr LL LINF=0x3f3f3f3f3f3f3f3f;
constexpr int INF=0x3f3f3f3f,N=1505;
using u32=uint32_t;using u64=uint64_t;
constexpr u32 MOD=998244353;
void freo(string name){
    freopen((name+".in").c_str(),"r",stdin);
    freopen((name+".out").c_str(),"w",stdout);
}
struct mint{
    u32 x;
    mint(u32 _x=0):x(_x>=MOD?_x-MOD:_x){}
    mint(int _x):x(_x){}
    mint(u64 _x):x(_x%MOD){}
    mint operator-(){
        return MOD-x;
    }
    mint operator+(mint m){
        return x+m.x;
    }
    mint&operator+=(mint m){
        return (*this)=(*this)+m;
    }
    mint operator-(mint m){
        return (*this)+(-m);
    }
    mint&operator-=(mint m){
        return (*this)=(*this)-m;
    }
    mint operator*(mint m){
        return u64(x)*m.x;
    }
    mint&operator*=(mint m){
        return (*this)=(*this)*m;
    }
};
mint qpow(mint a,LL b){
    mint x=1;while(b){
        if(b&1)x*=a;
        a=a*a,b>>=1;
    }
    return x;
}
mint inv(mint x){
    return qpow(x,MOD-2);
}
ostream&operator<<(ostream&o,mint m){
    return o<<m.x;
}
int n;mint ans=0;
array<vector<int>,N>e;
array<int,N>sz,mxlen;
array<array<mint,N>,N>dp;
array<mint,N>iii;
void dfs(int u,int p){
    // assert(false);
    if(p)e[u].erase(find(e[u].begin(),e[u].end(),p));
    if(e[u].empty()){
        dp[u][1]=1;
        sz[u]=1;
        mxlen[u]=1;
        return;
    }
    // assert(false);
    sz[u]=1;for(int v:e[u]){
        dfs(v,u),sz[u]+=sz[v];
        mxlen[u]=max(mxlen[u],mxlen[v]+1);
    }
    int len=e[u].size();
    vector<int>spre(len+3),ssuf(n+3);
    vector<array<mint,N>>gpre(n+3),gsuf(n+3);
    gpre[0][0]=gsuf[len+1][0]=1;
    f(j,1,len){
        int v=e[u][j-1];
        f(i1,0,spre[j-1])f(i2,0,mxlen[v])
            gpre[j][i1+i2]+=gpre[j-1][i1]*dp[v][i2];
        spre[j]=spre[j-1]+mxlen[v];
    }
    fr(j,len,1){
        int v=e[u][j-1];
        f(i1,0,ssuf[j+1])f(i2,0,mxlen[v])
            gsuf[j][i1+i2]+=gsuf[j+1][i1]*dp[v][i2];
        ssuf[j]=ssuf[j+1]+mxlen[v];
    }
    f(j,1,len){
        int v=e[u][j-1];
        array<mint,N>g{};
        array<__uint128_t,N>_g{};
        f(i1,0,spre[j-1])f(i2,0,ssuf[j+1])
            _g[i1+i2]+=(u64)gpre[j-1][i1].x*gsuf[j+1][i2].x;
        f(i,0,spre[j-1]+ssuf[j+1])g[i]=u64(_g[i]%MOD);
        // if(u==2){
            // cerr<<"u=2 show"<<endl;
        //     cerr<<v<<endl;
        //     f(i,0,spre[j-1]+ssuf[j+1]){
        //         cerr<<i<<' '<<g[i]<<endl;
        //     }
        // }
        mint sp=0;
        f(t,1,mxlen[v]){
            mint sinv=0;
            __uint128_t _si=0;
            f(i,0,spre[j-1]+ssuf[j+1]){
                _si+=(u64)g[i].x*iii[i+t].x;
            }
            sinv=u32(_si%MOD);
            mint pt=sinv*t*dp[v][t];
            // if(u==2){
            //     cerr<<"u=2 show2"<<endl;
            //     cerr<<v<<' '<<t<<' '<<pt<<endl;
            // }
            sp+=pt;
            dp[u][t+1]+=pt;
        }
        assert(sz[v]);
        // assert(sp.x==0);
        ans+=(mint(1)-sp)*sz[v];
    }
    assert(mxlen[u]<=sz[u]);
    // {
    //     mint sum=0;
    //     f(i,0,mxlen[u])sum+=dp[u][i];
    //     cerr<<u<<' '<<sum.x<<endl;
    // }
}
int main(){
    freo("recollector");
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    f(i,1,500)iii[i]=inv(i);
    int c,t;cin>>c>>t;while(t--){
        cin>>n;
        sz.fill(0);mxlen.fill(0);
        f(u,1,n){
            e[u].clear();
            dp[u].fill(mint(0));
        }
        bool isA=true;
        fu(j,1,n){
            int u,v;cin>>u>>v;
            isA&=u==j&&v==j+1;
            e[u].emplace_back(v);
            e[v].emplace_back(u);
        }
        if(isA){
            cout<<0<<endl;
            continue;
        }
        dfs(1,0);
        cout<<ans<<endl;
        ans=0;
        // break;
    }
}