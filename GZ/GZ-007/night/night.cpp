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
    const ll N=205;
    ll n,m,a[N],b[N];
    namespace sub1 {
        ll tmp[N*4],hh,tt;
        ll ans[N*4],tot;
        bool dfs(ll dep) {
            if(tt-hh+1==m) {
                bool flag=1;
                FOR(i,hh,tt) flag&=(tmp[i]==b[i-hh+1]);
                // FOR(i,hh,tt) cerr<<tmp[i]<<" ";
                // cerr<<endl;
                return flag;
            }
            ll a1=tmp[hh],a2=tmp[hh+1],a3=tmp[tt],a4=tmp[tt-1];
            hh+=2,tt++;
            tmp[tt]=a1^a2;
            if(dfs(dep+1)) {
                ans[++tot]=1; return 1;
            }
            hh-=2,tt--;
            tt-=2,hh--;
            tmp[hh]=a3^a4;
            if(dfs(dep+1)) {
                ans[++tot]=2; return 1;
            }
            return 0;
        }
        void main() {
            hh=n+1,tt=hh+n-1;
            FOR(i,hh,tt) tmp[i]=a[i-hh+1];
            tot=0;
            if(dfs(1)) {
                cout<<"Yes\n";
                rof(i,tot,1) cout<<ans[i]<<" ";
                cout<<"\n";
            } else {
                cout<<"No\n";
            }
        }
    }

    namespace sub2 {
        ll f[N][N][N][3],pre[N][N][N][3];
        void init() {
            memset(f,-1,sizeof f);
            memset(pre,-1,sizeof pre);
        }
        bool chk(ll a,ll b,ll c,ll now) { // a b c  a=c=now
            ll & d=f[a][b][c][now];
            if(d!=-1) return d;
            if(d==2 && a==0 && b==1 && c==1) return d=1;
            if(d==1 && a==1 && b==1 && c==0) return d=1;
            if(a+c==1 && b==1) return d=0;
            if(a>=2) {
                if(chk(a-2,b,c+1,now)) {pre[a][b][c][now]=1; return d=1;}
            }
            if(a==0 && b>=2) {
                if(chk(b-2,c,1,3-now)) {pre[a][b][c][now]=1; return d=1;}
            }
            if(c>=2) {
                if(chk(a+1,b,c-2,now)) {pre[a][b][c][now]=2; return d=1;}
            }
            if(c==0 && b>=2) {
                if(chk(1,a,b-2,3-now)) {pre[a][b][c][now]=2; return d=1;}
            }
            return d=0;
        }
        ll ans[N],tot;
        void putsans(ll a,ll b,ll c,ll now) {
            if(a+c==1 && b==1) return ;
            ans[++tot]=pre[a][b][c][now];
            if(pre[a][b][c][now]==1) {
                if(a==0) {
                    putsans(b-2,c,1,3-now);
                } else {
                    putsans(a-2,b,c+1,now);
                }
            } else {
                if(c==0) {
                    putsans(1,a,c-2,3-now);
                } else {
                    putsans(a+1,b,c-2,now);
                }
            }
        }
        ll sum[N];
        void main() {
            init();
            tot=0;
            FOR(i,1,n) sum[i]=sum[i-1]^a[i];
            if(sum[n]!=(b[1]^b[2])) {
                cout<<"No\n";
                return ;
            }
            bool flag=0;
            FOR(ql,1,n) {
                FOR(qr,ql,n) {
                    if(flag) break;
                    ll a=ql-1,b=qr-ql+1,c=n-qr;
                    if(a+c==0 || b==0) continue;
                    if(chk(a,b,c,1) && (sum[qr]^sum[ql-1])==Mine::b[1]) {
                        putsans(a,b,c,1);
                        cout<<"Yes\n";
                        FOR(i,1,tot) {
                            cout<<ans[i]<<" ";
                            cout<<"\n";
                        }
                        flag=1;
                        break;
                    }
                    if(chk(a,b,c,2) && (sum[qr]^sum[ql-1])==Mine::b[2]) {
                        putsans(a,b,c,2);
                        cout<<"Yes\n";
                        FOR(i,1,tot) {
                            cout<<ans[i]<<" ";
                            cout<<"\n";
                        }
                        flag=1;
                        break;
                    }
                }
            }
            if(!flag) {
                cout<<"No\n";
            }
        }
    }
    namespace sub3 {
        void main() {
            ll sum=0;
            FOR(i,1,n) sum^=a[i];
            cerr<<sum<<" "<<b[1]<<endl;
            if(sum==b[1]) {
                cout<<"Yes\n";
                FOR(i,1,n-1) {
                    cout<<"1 ";
                }
                cout<<"\n";
            } else {
                cout<<"No\n";
            }
        }
    }
    void init() {
        sub2::init();
    }
    void main() {
        n=read(),m=read();
        FOR(i,1,n) a[i]=read();
        FOR(i,1,m) b[i]=read();
        if(n<=16 && m<=16) {
            sub1::main();
        } else if(m==1) {
            sub3::main();
        }
    }
}

bool TT=0;

signed main() {
    DB T=clock();
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    Mine::init();
    CASE=Mine::read();
    ll _=Mine::read();
    // ll _=1;
    while(_--) Mine::main();
    // cerr<<"\n\nmem: "<<(&TT-&BB)<<endl;
    // cerr<<"\n\n----------------\n Time::"<<(clock()-T)*1.0/CLOCKS_PER_SEC;
    return 0;
}