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

mt19937 eng(chrono::steady_clock::now().time_since_epoch().count());
void work(){
    int C=4,T=10;
    cout<<C<<' '<<T<<'\n';
    while(T--){
        int n=eng()%16+1;
        while(n%3!=0)n=eng()%16+1;
        int m=2;
        cout<<n<<' '<<m<<'\n';
        for(int i=1;i<=n;i++)cout<<eng()%4<<' ';
        cout<<'\n';
        for(int i=1;i<=m;i++)cout<<eng()%4<<' ';
        cout<<'\n';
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
