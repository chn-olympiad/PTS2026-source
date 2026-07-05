#include "starmap.h"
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
void init(int c, int t) {
    return;
}
vector<int> e[maxn];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	for(int i=1;i<=n;i++) e[i].clear();
	for(int i=0;i<m;i++){
		e[u[i]].pb(v[i]);
		e[v[i]].pb(u[i]);
	}
	cout<<(n*(n-1))/2<<endl;
}
