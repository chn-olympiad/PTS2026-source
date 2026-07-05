#include <bits/stdc++.h>
using namespace std;
int dp[505][505], pre[505][505];
int n, m, a[505], b[505], f[505][505], Pre[505][505], sum[505];
deque<int> dq;

bool check(int l, int r, int L, int R, bool op){
	if(l > r && L > R) return 1;
	if(l > r || L > R) return 0;
	
	for(int i = l - 1; i <= r; i++){
		for(int cnt = 0; cnt <= r - l + 1; cnt++){
			f[i][cnt] = Pre[i][cnt] = 0;
		}
	}
	
	f[l - 1][0] = 1;
	int MAXN = min(r - l + 1, R - L + 1);
	for(int i = l - 1; i < r; i++){
		for(int cnt = 0; cnt < MAXN; cnt++){
			if(f[i][cnt]){
				for(int nxt = i + 1; nxt <= r; nxt++){
					bool flag = 1;
					if(op == 1){
						if(dp[0][nxt - i] == op) flag = 1;
						else flag = 0;
					} else {
						if(dp[nxt - i][0] == op) flag = 1;
						else flag = 0;
					}
					if((sum[nxt] ^ sum[i]) == b[L + cnt] && flag){
						Pre[nxt][cnt + 1] = i;
						f[nxt][cnt + 1] = 1;
					}
				}
			}
		}
	}
	
//	for(int i = 2; i <= 4; i++){
//		for(int j = 0; j <= 1; j++){
//			cout << "!!! " << i << " " << j << " " << f[i][j] << "\n";
//		}
//	}
	return (f[r][R - L + 1] == 1);
}
void solve(bool ok){
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	for(int i = 1; i <= n; i++) sum[i] = (sum[i - 1] ^ a[i]); 
	
//	if(ok){
//		cout << "-------------------------------------------\n";
//		cout << n << " " << m << "\n";
//		for(int i = 1; i <= n; i++) cout << a[i] << " ";
//		cout << "\n";
//		for(int i = 1; i <= m; i++) cout << b[i] << " ";
//		cout << "\n";
//	}
	if(n - m <= 15){
		for(int S = 0; S < (1 << (n - m)); S++){
			while(!dq.empty()) dq.pop_front();
			
			for(int i = 1; i <= n; i++) dq.push_back(a[i]);
			
			for(int i = 0; i < n - m; i++){
				int it = (S >> i) % 2 + 1;
				if(it == 1){
					int x = dq.front();
					dq.pop_front();
					int y = dq.front();
					dq.pop_front();
					dq.push_back((x ^ y));
				} else {
					int x = dq.back();
					dq.pop_back();
					int y = dq.back();
					dq.pop_back();
					dq.push_front((x ^ y));
				}
			}
			
			if((int)dq.size() == m){
				bool flag = 0;
				for(int i = 0; i < m; i++){
					if(dq[i] != b[i + 1]) flag = 1;
				}
				if(!flag){
					cout << "Yes\n";
					for(int i = 0; i < (n - m); i++){
						cout << ((S >> i) % 2) + 1 << " ";
					}
					cout << "\n";
					return ;
				}
			}
		}
		cout << "No\n";
		return ;
	}
	
	if(m == 1){
		int s = 0;
		for(int i = 1; i <= n; i++) (s ^= a[i]);
		
		if(s == b[m]){
			cout << "Yes\n";
			for(int i = 1; i <= n - m; i++) cout << "1 ";
		} else {
			cout << "No\n";
		}
		return ;
	}
	
//	check(3, 4, 2, 2, 2);
	for(int x = 0; x <= n; x++){
		for(int y = x + 2; y <= n + 1; y++){
			if(!dp[x][n + 1 - y]) continue;
			
			int s = (sum[x] ^ sum[n] ^ sum[y - 1]);
			int p = dp[x][n + 1 - y];
//			cout << x << " " << y << " " << p << "\n";
			if(p == 1){
				for(int i = x + 1; i < y; i++){
					for(int pa = i + 1, pb = 1, cnt = m - 1; pa < y && pb <= m; pa++, pb++, cnt--){
						if((sum[i] ^ sum[x]) == b[cnt + 1] && s == b[cnt] && dp[0][i - x] == 2){
							if(check(i + 1, y - 1, 1, cnt - 1, 1)){
								cout << "Yes\n";
								for(int qwq = 1; qwq <= n - m; qwq++) cout << "1 ";
								cout << "\n";
								return ;
							}
						}
						if(a[pa] != b[pb]) break;
					}
				}
				
				for(int pa = x + 1, pb = 1, cnt = m; pa < y && pb <= m; pa++, pb++, cnt--){
					if(s == b[cnt] && check(x + 1, y - 1, 1, cnt - 1, 1)){
						cout << "Yes\n";
						for(int qwq = 1; qwq <= n - m; qwq++) cout << "1 ";
						cout << "\n";
						return ;
					}
				}
			} else {
				for(int i = x + 1; i < y; i++){
					if((sum[i - 1] ^ sum[y - 1]) == b[1] && s == b[2] && dp[y - i][0] == 1){
						if(check(x + 1, i - 1, 3, m, 2)){
							cout << "Yes\n";
							for(int qwq = 1; qwq <= n - m; qwq++) cout << "1 ";
							cout << "\n";
							return ;
						}
					}
				}
//				if(s == b[1]) cout << "!!!!!!! " << x + 1 << " " << y - 1 << " " << 2 << " " << m << "\n";
				if(s == b[1] && check(x + 1, y - 1, 2, m, 2)){
					cout << "Yes\n";
					for(int qwq = 1; qwq <= n - m; qwq++) cout << "1 ";
					cout << "\n";
					return ;
				}
			}
		}
	} 
	cout << "No\n";
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	dp[1][0] = 1; dp[0][1] = 2;
	for(int s = 2; s <= 500; s++){
		for(int i = 0; i <= 250; i++){
			if(0 <= s - i && s - i <= 250){
				int j = s - i;
				if(i >= 2){
					if(dp[i - 2][j + 1]){
						pre[i][j] = 1;
						dp[i][j] |= dp[i - 2][j + 1];
					}
				}
				if(j >= 2){
					if(dp[i + 1][j - 2]){
						pre[i][j] = 2;
						dp[i][j] |= dp[i + 1][j - 2];
					}
				}
			}
		}
	}
	int c, t;
	cin >> c >> t;
	for(int qwq = 1; qwq <= t; qwq++){
		if(qwq == 53) solve(1);
		else solve(0);
	}
	return 0;
}
