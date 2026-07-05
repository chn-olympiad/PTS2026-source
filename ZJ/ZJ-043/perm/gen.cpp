#include <bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
mt19937 f(chrono::steady_clock::now().time_since_epoch().count());
int rd(int l,int r){return f()%(r-l+1)+l;}
int a[N];
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    cout<<"0 1\n";
    int n=1e2;cout<<n<<'\n';
    for(int i=0;i<n;i++)a[i]=i;
    shuffle(a,a+n,f);
    for(int i=0;i<n;i++)cout<<a[i]<<' ';cout<<'\n';
    return 0;
}