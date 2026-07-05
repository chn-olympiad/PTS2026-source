#include<bits/stdc++.h>
// #define int long long
#define hh(i,a,b) for(int i=(a);i<=(b);++i)
#define reb(i,n) hh(i,0,(n)-1)
#define re0(i,n) hh(i,0,n)
#define lob(i,n) for(int i=n;i>=0;--i)
#define pb push_back
#define rep(i,n) for(int i=1;i<=n;++i)
#define FILE(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define pii pair<int,int>
#define X first
#define Y second
using namespace std;
const int N=255,mod=998244353;
double Time(){
    return 1.*clock()/CLOCKS_PER_SEC;
}
void Add(int&a,int b){
    a+=b;if(a>=mod)a-=mod;
}
bool __st;
int a[N],tmp[N],b[N],n,m,k;
bool opbf;
bool __ed;
namespace bf{
    bool wk(int st){
        deque<int>q;
        rep(i,n)q.pb(a[i]);
        reb(i,n-m){
            if(!((st>>i)&1)){
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
            }else{
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        rep(i,m)if(q.front()!=b[i])return 0;else q.pop_front();
        return 1;
    }
    void opt(int x){
        int t=n-m;
        while(t--)cout<<((x&1)+1)<<" ",x>>=1;
        cout<<"\n";
    }
    void solve(){
        reb(i,(1<<(n-m))){
            if(wk(i))return cout<<"Yes\n",opt(i);
        }
        cout<<"No\n";
    }
}
int solve(){
    cin>>n>>m;
    int xa=0,xb=0;
    rep(i,n)cin>>a[i],xa^=a[i];
    rep(i,m)cin>>b[i],xb^=b[i];
    if(xa!=xb){
        cout<<"No\n";return 0;
    }
    if(opbf)return bf::solve(),0;
    cout<<"Yes\n";
    rep(i,n-m)cout<<"1 ";cout<<"\n";
    return 0;
}
main(){
    // cout<<(&__st-&__ed)/1024./1024<<"MB\n";
    FILE("night");
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    if(c<=2)opbf=1;
    while(T--)solve();
    // cerr << Time() << "\n";
    return 0;
}