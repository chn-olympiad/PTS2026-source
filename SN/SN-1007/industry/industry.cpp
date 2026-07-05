//cfl422 f931k
#include <bits/stdc++.h>
using namespace std;
#define endl "\n"
#define fir first
#define sec second
#define pb push_back
#define mkp make_pair
#define sz(s) (ll)(s.size())
#define all(v) v.begin(),v.end()
#define strep(i,s) for(int i=0;i<sz(s);i++)
#define streps(i,s) for(auto i:s)
#define fastread ios::sync_with_stdio(false),cin.tie(0),cout.tie(0)
typedef long long ll;
typedef unsigned long long ull;
typedef long double ldb;
typedef pair<ll,ll> pl;
#define Mode 1 //  1!!!!
#define filename "industry" // filename!!
string testcase;
void solve();
signed main(){
	#if Mode == 1
	freopen(filename".in","r",stdin);
	freopen(filename".out","w",stdout);
	#elif Mode == 2
	cin>>testcase;
	freopen((filename+testcase+".in").c_str(),"r",stdin);
	freopen((filename+testcase+".out").c_str(),"w",stdout);
	#endif
	#if Mode != 0
	fastread;
	#endif
	
	solve();
	
	return 0;
}
void solve(){
	
}
