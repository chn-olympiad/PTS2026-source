#include<bits/stdc++.h>
using namespace std;
#define fi first
#define sc second
#define pii pair<int,int>
#define pdd pair<double,double>
#define pb push_back
#define umap unordered_map
#define mset multiset
#define pq priority_queue
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define fixs fixed<<setprecision
#define FileIn(x) freopen(x".in","r",stdin)
#define FileOut(x) freopen(x".out","w",stdout)
#define FileIO(x) FileIn(x),FileOut(x)
const int maxn=1e6+10,N=5;
mt19937_64 rd(chrono::steady_clock::now().time_since_epoch().count());
int p[maxn];
void solve(){
    cout<<N<<endl;
    // shuffle(p+1,p+N+1,rd);
    next_permutation(p+1,p+N+1);
    for(int i=1;i<=N;i++) cout<<p[i]<<" ";
    cout<<endl;
}
int main(){
    freopen("perm3.in","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    int c=0,t=120;
    cout<<c<<" "<<t<<endl;
    for(int i=1;i<=N;i++) p[i]=i-1;
    while(t--) solve();
    return 0;
}