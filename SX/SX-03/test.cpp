#include <bits/stdc++.h>

#define ll long long
#define i128 __int128
#define vei vector<int>
#define pii pair<int,int>
#define pq priority_queue
#define pb push_back
#define fi first
#define se second
#define ub upper_bound
#define lb lower_bound
#define In(x) freopen(x".in","r",stdin)
#define Out(x) freopen(x".out","w",stdout)
#define File(x) (In(x),Out(x))
using namespace std;


void solve(){

}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    cin>>c>>T;
    while(T--) solve();
    return 0;
}
/*
ulimit -v 1024000
ulimit -s 1024000
g++ -std=c++14 -O2 -static -Wall -Wextra -Wshadow a.cpp -o a
time ./a
./a <a.in >a.out
diff -ZB a.out a.ans
*/