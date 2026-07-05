//Believe Yourself.Believe It.
#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ull=unsigned long long;
using pii=pair<int,int>;
#define fi first
#define se second
#define mp make_pair
#define debug1(x) cerr<<(#x)<<"="<<(x)<<" "
#define debug2(x) cerr<<(#x)<<"="<<(x)<<"\n"
template<class T>
inline void operator += (vector<T>&pa,const T &pb){pa.emplace_back(pb);}
vector<int>v[maxn];
int c,n;
namespace Solve1{
    void solve(){
        int x=0;
        for(int i=1;i<=n;i++){
            if(n==2 or (int)(v[i].size())>2){
                x=i;break;
            }
        }
        assert(x);
        int m;cin>>m;
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            
        }
    }
}
namespace ARIS2_0{
    void solve(){
        cin>>c>>n;
        for(int i=1,x,y;i<n;i++){
            cin>>x>>y;
            v[x]+=y;v[y]+=x;
        }
        if(c==1)return Solve1::solve();
        if(c==2)return Solve2::solve();
        if(3<=c and c<=4)return Solve3::solve();
        if(5<=c and c<=8)return Solve5::solve();
        //随机
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    // cin>>T;
    while(T--)ARIS2_0::solve();
    return 0;
}
/*
g++ -std=gnu++14 -Wall -Wextra -Wshadow -Wconversion -fsanitize=address,undefined grader.cpp code.cpp -o code
*/