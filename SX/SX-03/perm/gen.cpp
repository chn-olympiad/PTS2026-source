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
bool vis[10];
int a[10];
void dfs(int dep){
    if(dep==6){
        cout<<6<<endl;
        for(int i=0;i<6;i++) cout<<a[i]<<' ';
        cout<<endl;
        return;
    }
    for(int i=0;i<6;i++){
        if(vis[i]) continue;
        vis[i]=1;
        a[dep]=i;
        dfs(dep+1);
        vis[i]=0;
    }
}
void solve(){
    cout<<0<<' '<<6*5*4*3*2*1<<endl;
    dfs(0);
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,T=1;
    // cin>>c>>T;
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