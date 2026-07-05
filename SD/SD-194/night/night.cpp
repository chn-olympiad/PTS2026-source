#include<bits/stdc++.h>
#define endl '\n'
#define MSOD

using namespace std;
using ll = long long;

constexpr ll N = 5e3 + 5, M = 255;

bool ok;
int n, m, top;
int a[N], b[N], op[N]; 
inline void dfs(int stp, int l, int r) {
	if(ok) {return;}
	if(stp == 0) {
		for(int i = l ; i <= r ; i ++) {
			if(b[i - l + 1] != a[i]) {
				return;
			}
		}
		ok = true;
		cout<<"Yes"<<endl;
		for(int i = 1 ; i <= n - m ; i ++) {
			cout<<op[i]<<" \n"[i == n - m];
		}
		return;
	} else {
		op[++ top] = 1;
		int tmp0 = a[l], tmp1 = a[l + 1];
		a[r + 1] = a[l] ^ a[l + 1];
		dfs(stp - 1, l + 2, r + 1);
		if(ok) {return;}
		a[l] = tmp0, a[l + 1] = tmp1;
		op[top] = 2;
		tmp0 = a[r - 1], tmp1 = a[r];
		a[l - 1] = a[r - 1] ^ a[r];
		dfs(stp - 1, l - 1, r - 2);
		a[r - 1] = tmp0, a[r] = tmp1; 
	}
}
inline void solve() {
	cin>>n>>m;
	top = 0, ok = false;
	for(int i = 1 ; i <= n ; i ++) {
		cin>>a[M + i];
	}
	for(int i = 1 ; i <= m ; i ++) {
		cin>>b[i];
	} 
	if(m == 1) {
		int xr = 0;
		for(int i = 1 ; i <= n ; i ++) {
			xr ^= a[M + i];
		}
		if(xr == b[1]) {
			cout<<"Yes"<<endl;
			for(int i = 1 ; i <= n - m ; i ++) {
				cout<<1<<" \n"[i == n - m];
			}
		} else {
			cout<<"No"<<endl;
		}
		return;
	}
	dfs(n - m, M + 1, M + n);
	if(!ok) {
		cout<<"No"<<endl;
	}
	return;
}
signed main() {
	ios::sync_with_stdio(false), cout.tie(0), cin.tie(0);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int TC = 1;
#ifdef MSOD
	cin>>TC>>TC;
#endif
	while(TC --) {solve();}
	return 0;
}
