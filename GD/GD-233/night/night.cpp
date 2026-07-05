#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fi first
#define se second
#define pii pair<int, int>
using namespace std;

const int maxn = 10000;
int n, m, a[maxn], b[maxn], t[maxn], l, r, C;

namespace solve1{
	bool check(){
		return 1 <= C && C <= 2;
	}
	void solve(){
		for(int i = 0; i < 1 << n - m; i++){
			for(int j = 1; j <= n; j++) t[j + n] = a[j];
			l = n + 1; r = n * 2;
			for(int j = 0; j < n - m; j++){
				if(i >> j & 1) t[--l] = t[r] ^ t[r - 1], r -= 2;
				else t[++r] = t[l] ^ t[l + 1], l += 2;
			}
	//		for(int i = l; i <= r; i++) cout << t[i] << ' '; cout << '\n';
			bool f = 1;
			for(int j = 1; j <= m; j++) f &= (b[j] == t[l + j - 1]);
			if(f){
				cout << "Yes\n";
				for(int j = 0; j < n - m; j++) cout << (i >> j & 1) + 1 << ' ';
				cout << '\n';
				return ;
			}
		}
		cout << "No\n";
	}
}

namespace solve2{
	bool check(){
		return C == 3;
	}
	void solve(){
		int s = 0; for(int i = 1; i <= n; i++) s ^= a[i];
		if(s != b[1]){
			cout << "No\n";
		}else{
			cout << "Yes\n";
			for(int i = 1; i <= n - m; i++) cout << 1 << ' ';
			cout << '\n';
		}
	}
}

namespace solve3{
	bool check(){
		return 4 <= C && C <= 6;
	}
	int l, r, ans[maxn], tot;
	pii t[maxn];
	void solve(){
		for(int x = 1; x <= n; x++){
			for(int p = x + 1; p <= n; p++){
				for(int i = 1; i <= n; i++) t[i + n] = {a[i], i <= x || i > p};
				l = n + 1; r = n * 2;
				tot = 0;
				while(r - l + 1 > 2){
					if(t[l].se == t[l + 1].se) {
						t[++r] = {t[l].fi ^ t[l + 1].fi, t[l].se};
						l += 2;
						ans[++tot] = 1;
					}else if(t[r].se == t[r - 1].se){
						t[--l] = {t[r].fi ^ t[r -  1].fi, t[r].se};
						r -= 2;
						ans[++tot] = 2;
					}else {
						break;
					}
				}
				if(r - l + 1 == 2 && t[l].fi == b[1] && t[l + 1].fi == b[2]){
					cout << "Yes\n";
					for(int i = 1; i <= tot; i++){
						cout << ans[i] << ' ';
					}
					cout << '\n';
					return ;
				}
			}
		}
		cout << "No\n";
	}
}

void solve(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	if(solve1::check()){
		solve1::solve();
		return ;
	}
	if(solve2::check()){
		solve2::solve();
		return ;
	}
	if(solve3::check()){
		solve3::solve();
		return ;
	}
	int s = 0; for(int i = 1; i <= n; i++) s ^= a[i]; for(int i = 1; i <= m; i++) s ^=  b[i];
	if(s){
		cout << "No\n";
		return ;
	}
	for(int i = 0; i < 30; i++){
		int s1 = 0, s2 = 0;
		for(int j = 1; j <= n; j++){
			s1 += a[j] >> i & 1;
		}
		for(int j = 1; j <= m; j++){
			s2 += b[j] >> i & 1;
		}
		if(s1 < s2){
			cout << "No\n";
			return ;
		}
	}
	cout << "Yes\n";
	for(int i = 1; i <= n - m; i ++) cout << 1 << ' '; cout << '\n';
}

signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
		
	int t; cin >> C >> t; while(t--) solve();	
	
	return 0;
}
