/*
bro you are good
just do it
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long
#define L(i,j,k) for(int i = (j);i <= (k);++i)
#define R(i,j,k) for(int i = (j);i >= (k);--i)
const int T = 2e5+10;
int n,m,op;
int a[T],b[T];
int c[T];

bool check() {
	L(i,1,m) {
		if(b[i] != a[i]) return false;
	} 
	return true;
}
void print() {
	cout << "Yes\n";
	L(i,1,n-m) {
		cout << c[i] << ' ';
	}
	cout << '\n';
}
bool dfs(int ceng) {
	if(ceng > n-m) {
		if(check()) {
			print();
			return true;
		}
	}
	bool ji;
	int lv[17] = {};
	L(i,1,n) {
		lv[i] = a[i];
	}
	int l = a[1]^a[2];
	L(j,3,n-ceng) a[j-2] = a[j];
	a[n-ceng] = l;
	c[ceng] = 1;
	ji = dfs(ceng+1);
	if(ji) return true;
	
	l = a[n-ceng]^a[n-ceng+1];
	R(j,n-ceng,2) a[j] = a[j-1];
	a[1] = l;
	c[ceng] = 2;
	ji = dfs(ceng+1);
	if(ji) return true;
	
	L(i,1,n) a[i] = lv[i];
	return false;
}
void solve() {
	cin >> n >> m;
	L(i,1,n) cin >> a[i];
	L(i,1,m) cin >> b[i];
	if(m == 1) {
		int v = 0;
		L(i,1,n) v ^= a[i];
		if(v == b[1]) {
			cout << "Yes\n";
			L(i,1,n-m) cout << 1 << ' ';
			cout << '\n';
		}
		return ;
	}
//	g = 0;
	bool x = dfs(1);
	if(!x) {
		cout << "No\n";
//		cout << '\n';
	}
}
signed main() {
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	ios::sync_with_stdio(false);cin.tie(0);
	int t;cin >> op >> t;while(t--)
	solve();
	return 0;
}

