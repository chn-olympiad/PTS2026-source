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
    void solve(){
        
    }
}
signed main(){
    // ios::sync_with_stdio(0);
    // cin.tie(0);
    for(int T=1;;T++){
        cout<<"Case "<<T<<":\n";
        if(system("./gen > data.in"))return 0;
        if(system("./code < data.in > data.out"))return 0;
        if(system("./bf < data.in > data.ans"))return 0;
        if(system("diff -Z data.out data.ans"))return 0;
    }
}