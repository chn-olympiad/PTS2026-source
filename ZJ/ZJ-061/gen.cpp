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
constexpr int maxn=13;
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int ld(int l,int r){return rnd()%(r-l+1)+l;}
namespace ARIS2_0{
    void solve(){
        int n=maxn;
        cout<<n<<"\n";
        for(int i=1;i<n;i++){
            cout<<i<<" "<<ld(i+1,n)<<"\n";
        }
        cout<<"\n";
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    // cin>>T;
    cout<<"0 1"<<"\n";
    while(T--)ARIS2_0::solve();
}