#include <bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
mt19937 f(chrono::steady_clock::now().time_since_epoch().count());
int rd(int l,int r){return f()%(r-l+1);}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cout<<"0 1\n";
    int n=5e3;cout<<n<<'\n';
    for(int i=1;i<n;i++)cout<<i<<' '<<i+1<<'\n';
    return 0;
}