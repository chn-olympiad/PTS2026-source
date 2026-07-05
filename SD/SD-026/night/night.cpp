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
int C;

int n,m,a[255],b[255];

namespace BF{
    void solve(){
        for(int S=0;S<(1<<(n-m));S++){
            vec<int> A(a+1,a+n+1);
            for(int i=0;i<n-m;i++){
                if(S>>i&1){
                    int z=A[0]^A[1];
                    A.erase(A.begin());
                    A.erase(A.begin());
                    A.eb(z);
                }else{
                    int z=A.back();
                    A.pop_back();
                    z^=A.back();
                    A.pop_back();
                    A.insert(A.begin(),z);
                }
            }
            if(A==vec<int>(b+1,b+m+1)){
                cout<<"Yes\n";
                for(int i=0;i<n-m;i++){
                    cout<<"21"[S>>i&1]<<' ';
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
}
namespace M1{
    void solve(){
        int xo=0;
        for(int i=1;i<=n;i++)xo^=a[i];
        if(xo==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)cout<<"1 ";
            cout<<'\n';
        }else{
            cout<<"No\n";
        }
    }
}
namespace M2{
    void solve(){
        for(int r=1;r<=n;r++){
            int to=n%3==0?0:n%3==2?1:2;
            exc(r%3!=to);
            int xo=0;
            for(int l=1;l<n;l++){
                xo^=a[(r-l+n)%n+1];
                if(xo==b[1]&&l%3!=0){
                    cout<<"Yes\n";
                    for(int i=1;i<=n-m;i++)cout<<"1 ";
                    cout<<'\n';
                    return;
                }
            }
        }
        cout<<"No\n";
    }
}

void work(){
    cin>>n>>m;
    int xo=0;
    for(int i=1;i<=n;i++)cin>>a[i],xo^=a[i];
    for(int i=1;i<=m;i++)cin>>b[i],xo^=b[i];
    if(xo!=0){
        cout<<"No\n";
        return;
    }
    if(C>=1&&C<=2)return BF::solve();
    if(m==1)return M1::solve();
    if(m==2)return M2::solve();
}
bool MED;
signed main(){
    freopen("night.out","w",stdout);
    freopen("night.in","r",stdin);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    int T=1;cin>>C>>T;while(T--)work();
    // cerr<<"memory: "<<abs(&MBG-&MED)/1048576.0<<" MB;\n";
}

