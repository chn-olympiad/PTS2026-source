/*


直接设 f[i][j][k] 表示一个前缀 i，当前末尾的0、1连续段长度为 j，然后当前的字典序小的东西有 k 个，直接dp？然后就能做BC性质了。
但是这个没有扩展的余力，可能还是需要一些构造性的东西。

*/

#include <bits/stdc++.h>
using namespace std;

// #define ll long long
#define ll int

#define FOR(i,a,b) for(ll i=(a);i<=(b);i++)
#define rof(i,a,b) for(ll i=(a);i>=(b);i--)
#define vi vector<ll>
#define VC vector
#define pii pair<ll,ll>
#define pb push_back
#define mkp make_pair
#define x first
#define y second
#define SZ(x) ((ll)(x).size())
#define BG(x) (begin(x))
#define ED(x) (end(x))
#define ppct __builin_popcountll
#define gmin(x,y) (x=min(x,y))
#define gmax(x,y) (x=max(x,y))
#define MD(x) ((x)%=mod)
#define DB long double


ll CASE;

bool BB=0;

namespace Mine {
    ll read() {
        ll x;
        cin>>x;
        return x;
    }
    const ll mod=998244353,N=2050,inf=1e9;
    string s;
    ll sum[N],n,K;
    namespace sub1 {
        pair<ll,string> ans;
        bool check(string t) {
            ll m=SZ(t)-1;
            bool flag=0;
            ll cnt=0;
            // cerr<<t<<" "<<s<<endl;
            FOR(i,0,m-n+1) {
                if(t.substr(i,SZ(s))==s) flag=1;
            }
            FOR(l,0,m) {
                FOR(r,l,m) {
                    if(t.substr(l,r-l+1)<s) cnt++;
                }
            }
            // cerr<<"  "<<flag<<" "<<cnt<<endl;
            return flag==1 && cnt==K;
        }
        // bool find=0;
        void dfs(ll dep,string t) {
            if(dep>=17) return ;
            if(check(t)) {
                gmin(ans,mkp(dep,t));
                return ;
            }
            dfs(dep+1,t+"1");
            dfs(dep+1,t+"0");
        }
        void main() {
            ans=mkp(inf,"Impossible");
            dfs(0,"");
            cout<<ans.y<<"\n";
        }
    }
    namespace sub2 {
        ll get(ll len) {
            ll ret=0;
            FOR(i,1,min(n-1,len)) {
                ret+=len-i+1;
            }
            // cerr<<n<<" "<<len<<" "<<ret<<endl;
            return ret;
        }
        ll f[2005][2],w[4050];
        pair<pii,ll> pre[4000][2005];
        void main() {
            ll len=0;
            string ans;
            ll res=0;
            memset(f,0x3f,sizeof f);
            FOR(i,0,K) w[i]=get(i);
            f[0][0]=0;
            FOR(i,0,K) {
                FOR(j,0,K) {
                    FOR(now,0,1) if(f[i][now]<=inf) {
                        if(i+w[j]<=K) {
                            ll &to=f[i+w[j]][now|(j>=n)];
                            if(f[i][now]+j<to) {
                                to=f[i][now]+j;
                                pre[i+w[j]][now|(j>=n)]=mkp(mkp(i,now),j);
                            }
                            // cerr<<i<<" "<<now<<" "<<i+w[j]<<endl;
                            // gmin(f[i+w[j]][now|(j>=n)],f[i][now]+j);
                        }
                    }
                }
            }
            // cerr<<f[K][1]<<" "<<f[K][0]<<endl;
            if(f[K][1]>=1e9) {
                cout<<"Impossible"<<"\n";
                return ;
            }
            pii now=mkp(K,1);
            while(now.x!=0) {
                FOR(i,1,pre[now.x][now.y].y) {
                    ans="0"+ans;
                }
                now=pre[now.x][now.y].x;
                // cerr<<now.x<<" "<<now.y<<endl;
                if(now.x!=0) ans="1"+ans;
            }
            cout<<ans<<"\n";
            // memset(f,0x3f,)
            // while(K) {
            //     ll tmp=0;
            //     if(K<get(1)) {
            //         ans="Impossible";
            //         break;
            //     }
            //     while(K>=get(tmp+1)) tmp++;
            //     K-=get(tmp);
            //     gmax(res,tmp);
            //     FOR(i,1,tmp) ans=ans+"0";
            //     if(K) ans=ans+"1";
            // }
            // if(res<n) {
            //     ans="Impossible";
            // }
            // cout<<ans<<"\n";

        }
    }
    void main() {
        n=read(),K=read();
        cin>>s;
        s=s;
        if(CASE<=3) {
            sub1::main();
        } 
        else {
            sub2::main();
        }
    }
}

bool TT=0;

signed main() {
    DB T=clock();
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    // Mine::init();
    CASE=Mine::read();
    ll _=Mine::read();
    // ll _=1;
    while(_--) Mine::main();
    // cerr<<"\n\nmem: "<<(&TT-&BB)<<endl;
    // cerr<<"\n\n----------------\n Time::"<<(clock()-T)*1.0/CLOCKS_PER_SEC;
    return 0;
}