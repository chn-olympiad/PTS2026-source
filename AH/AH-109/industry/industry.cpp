#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);++i)
#define for2(i,a,b) for(int i=(a);i>=(b);--i)
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef long long LL;
typedef pair<int,int> P;
const int N = 1e5 + 5;
const int M = 1e5 + 5;
const int mod = 998244353;

int n,m;
vector<int> g[N];


void solve(){
    cin>>n;
    for1(i,2,n){
        int u,v;
        cin>>u>>v;
        g[u].pb(v);
        g[v].pb(u);
    }
    cin>>m;
    for1(i,1,m){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        cout<<(!((s*t)&1))<<"\n";
    }
    return ;
}

signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    int _c,Testcase=1;
cin>>_c;
    while(Testcase--){
        solve();
    }
    return 0;
}