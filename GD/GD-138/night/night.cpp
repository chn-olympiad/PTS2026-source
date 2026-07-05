#include <bits/stdc++.h>
using namespace std;
const int N = 300;
long long id, T, n, m;
int a[N], b[N], x[N];
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(nullptr) -> sync_with_stdio(false);
	for(cin >> id >> T; T --> 0;){
		cin >> n >> m;
		int s1 = 0, s2 = 0;
		for(int i=1; i<=n; i++) cin >> a[i], s1 ^= a[i];
		for(int i=1; i<=m; i++) cin >> b[i], s2 ^= b[i];
		if(s1 != s2){cout << "No\n"; continue;}
		if(m == 1){
			cout << "Yes\n";
			for(int i=1; i<n; i++) cout << "1 ";
			cout << "\n"; continue;
		} else if(n <= 16){
			for(int i=0; i<(1<<(n-m)); i++){
				deque<int> q;
				for(int i=1; i<=n; i++) q.push_back(a[i]);
				for(int j=0; j<n-m; j++){
					if(i >> j & 1){
						int x = q.back(); q.pop_back();
						int y = q.back(); q.pop_back();
						q.push_front(x ^ y);
					} else {
						int x = q.front(); q.pop_front();
						int y = q.front(); q.pop_front();
						q.push_back(x ^ y);
					}
				}
				for(int i=0; i<m; i++) if(q[i] != b[i+1]) goto no;
				cout << "Yes\n"; for(int j=0; j<n-m; j++) cout << (i >> j & 1) + 1 << ' ';
				cout << "\n"; goto done; no:;
			}
			cout << "No\n"; done: continue;
		} else if(m == 2){
			for(int i=1; i<=n; i++) x[i] = x[i-1] ^ a[i];
			for(int i=1; i<=n; i++){
				for(int j=1; j<=n; j++){
					int val = i <= j ? (x[j] ^ x[i-1]) : (x[n] ^ x[i-1] ^ x[j]);
					if(val == b[1]){cout << "Yes\n"; goto yes;}
				}
			}
			cout << "No\n"; continue; yes:
			for(int i=1; i<=n-m; i++) cout << '1' << " \n"[i==n-m];
		} else cout << "NO\n";
	}
	return 0;
}
