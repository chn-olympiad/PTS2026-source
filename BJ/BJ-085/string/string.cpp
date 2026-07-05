#include <bits/stdc++.h>
#define rep(i,a,b) for(int i(a);i<b;++i)
#define per(i,a,b) for(int i(a);i>b;--i)
#define rept(i,a,b) for(int i(a);i<=b;++i)
#define pert(i,a,b) for(int i(a);i>=b;--i)
#define ls(x) ((x)<<1)
#define rs(x) ((x)<<1|1)
#define lowbit(x) ((x)&-(x))
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define me(a,b) memset(a,b,sizeof(a))
#define umap unordered_map
#define uset unordered_set
#define mmap multimap
#define mset multiset
#define gc getchar
#define pc putchar
#define ll long long
#define ull unsigned long long
#define db double
#define ldb long double
#define pii pair<int,int>
using namespace std;
constexpr int N=1005;
string s;
int n,k;
namespace st13{
    void solve(){
        cin>>n>>k>>s;
        rep(len,n,15){
            rep(msk,0,1<<len){
                string t;
                rep(i,0,len) t+=48|(msk>>i&1);
                if(t.find(s)==string::npos) continue;
                int cnt=0;
                rep(i,0,len){
                    rep(j,i,len){
                        cnt+=t.substr(i,j-i+1)<s;
                    }
                }
                if(cnt==k){
                    cout<<t<<'\n';
                    return;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
namespace st46{
    void solve(){
        cin>>n>>k>>s;
        bool f=false;
        rept(i,n,3000){
            int cnt=(n-1)*i-(n-2)*(n-1)/2;
            if(cnt==k){
                while(i--) pc('0');
                pc('\n');
                f=true;
                break;
            }
        }
        if(!f) printf("Impossible\n");
    }
}
namespace st79{
    void solve(){
        cin>>n>>k>>s;
        bool f=false;
        rept(i,n,3000){
            int cnt=(n-1)*i-(n-2)*(n-1)/2;
            if(cnt==k){
                while(i--) pc('1');
                pc('\n');
                f=true;
                break;
            }
        }
        if(!f) printf("Impossible\n");
    }
}
signed main(){
    // freopen("string/string2.in","r",stdin);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin.tie(0)->sync_with_stdio(0);
    int c,t;
    cin>>c>>t;
    while(t--){
        if(1<=c&&c<=3) st13::solve();
        else if(4<=c&&c<=6) st46::solve();
        else if(7<=c&&c<=9) st79::solve();
        else st13::solve();
    }
    return 0;
}
