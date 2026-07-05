#include<bits/stdc++.h>
using namespace std;
bool MBG;
#define vec vector
#define pb push_back
#define eb emplace_back
#define SZ(a) ((int)((a).size()))
#define all(a) (a).begin(),(a).end()
#define pii pair<int,int>
#define x first
#define y second
#define exc(e) if(e)continue;
#define stop(e) if(e)break;
#define ret(e) if(e)return;
#define deb(v) cerr<<#v<<'='<<(v)<<"; "
#define debl(v) cerr<<#v<<'='<<(v)<<";\n"
#define inf ((long long)1.1e18)
#define int long long
template<class T>bool Min(T &x,T y){return x>y?x=y,1:0;}
template<class T>bool Max(T &x,T y){return x<y?x=y,1:0;}
const int mod=998244353;
void Add(int &x,int y){x=x+y<mod?x+y:x+y-mod;} 
int fpm(int x,int y){int ans=1;for(;y;y>>=1,x=1ll*x*x%mod)if(y&1)ans=1ll*ans*x%mod;return ans;}

int n=7;
map<int,bool> bk;
vec<pair<int,string> > S[100];
void out(int x){{
    for(int i=0;i<n;i++)cerr<<(x>>i&1);
    cerr<<':';
}}
void dfs(vec<int> a,string s){
    if(SZ(a)<=2){
        auto x=a[0],y=a[1];
        // if(__builtin_popcount(x)>__builtin_popcount(y))swap(x,y);
        // if(bk[x])return;
        bk[x]=1;
        S[__builtin_popcount(x)].pb({x,s});
        return;
    }
    {
        auto x=a[0],y=a[1];
        auto z=x^y;
        auto b=a;
        b.erase(b.begin());
        b.erase(b.begin());
        b.eb(z);
        dfs(b,s+"L");
    }
    {
        auto b=a;
        auto x=b.back();
        b.pop_back();
        auto y=b.back();
        b.pop_back();
        auto z=x^y;
        b.insert(b.begin(),z);
        dfs(b,s+"R");
    }
}
void work(){
    vec<int> a(n);
    for(int i=0;i<n;i++)a[i]=1<<i;
    dfs(a,"");
    for(int i=1;i<=n;i++){
        sort(all(S[i]));
        cerr<<"----\n";
        for(auto [x,y]:S[i]){
            out(x);
            cerr<<y<<'\n';
        }
    }
}
bool MED;
signed main(){
    // freopen(".in","r",stdin);
    // freopen(".out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;while(T--)work();
    cerr<<"memory: "<<abs(&MBG-&MED)/1048576.0<<" MB;\n";
}
