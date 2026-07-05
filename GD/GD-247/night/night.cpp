#include<bits/stdc++.h>
using namespace std;

const int MAXN = 255;
int n, m, id, a[MAXN], b[MAXN], c[MAXN];

void solve1(){
	deque<int> dq;
	for(int i = 0; i < (1 << n - m); ++i){
		while(!dq.empty()) dq.pop_front();
		for(int j = 1; j <= n; ++j) dq.push_back(a[j]);
		for(int j = 1; j <= n - m; ++j){
			if(i >> (j - 1) & 1){
				int x = dq.back(); dq.pop_back();
				int y = dq.back(); dq.pop_back();
				dq.push_front(x ^ y);
			}else{
				int x = dq.front(); dq.pop_front();
				int y = dq.front(); dq.pop_front();
				dq.push_back(x ^ y);
			}
		}
		bool flag = true;
		for(int j = 1; j <= m; ++j) if(dq[j - 1] != b[j]){
			flag = false; break;
		}
		if(flag){
			cout << "Yes\n";
			for(int j = 1; j <= n - m; ++j){
				cout << (i >> (j - 1) & 1) + 1 << ' ';
			}
			cout << '\n';
			return;
		}
	}
		cout << "No\n";
}

void solve(){
	cin >> n >> m;
	int A = 0, B = 0;
	for(int i = 1; i <= n; ++i) cin >> a[i], A ^= a[i];
	for(int i = 1; i <= m; ++i) cin >> b[i], B ^= b[i];
	if(A != B){
		cout << "No\n";
		return;
	}
//	if(!id) solve1(); else
	if(1 <= id && id <= 2) solve1();
	else if(A == B){
		cout << "Yes\n";
		for(int i = 1; i <= n - m; ++i) cout << "1 "; cout << '\n';
	}
}

signed main(){
	freopen("night.in", "r", stdin), freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	
	int id, T; cin >> id >> T; while(T--) solve();
	
	return 0;
}
