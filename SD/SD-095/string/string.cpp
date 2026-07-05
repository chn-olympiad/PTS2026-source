#include <bits/stdc++.h>
using namespace std;

int tag[2005];
int n, k, c, dp[2005][2][2005], val[2005], f[2005][2005], res[2005];
pair<int, int> pre[2005][2][2005];
string str;
deque<int> dq;
void solve(){
	cin >> n >> k >> str;
	
	if(c <= 3){
		for(int len = 1; len <= 15; len++){
			for(int S = 0; S < (1 << len); S++){
				string s = "";
				for(int i = 0; i < len; i++){
					if((S >> i) % 2) s += "1";
					else s += "0";
				}
				if(s.find(str) == -1) continue;
				
				int cnt = 0;
				for(int i = 0; i < len; i++){
					string t = "";
					for(int j = i; j < len; j++){
						t += s[j];
						if(t < str) {
							cnt++;
						} else break;
					}
				}
				if(cnt == k){
					cout << s << "\n";
					return ;
				}
			}
		}
		cout << "Impossible\n";
	} else if(c <= 6){
		for(int i = 1; i <= 500; i++){
			val[i] = 0;
			for(int j = 1; j < n; j++){
				val[i] += max(0, i - j + 1);
			}
		}
//		cout << val[2] << "\n";
		if(val[n] > k){
			cout << "Impossible\n";
			return ;
		}
		for(int i = 0; i <= 500; i++){
			for(int j = 0; j <= k; j++){
				dp[i][0][j] = dp[i][1][j] = 0;
				pre[i][0][j] = pre[i][1][j] = make_pair(0, 0);
			}
		}
		dp[0][0][0] = 1;
		for(int i = 0; i <= 500; i++){
			if(dp[i][1][k]){
				while(!dq.empty()) dq.pop_front();
				
				int j = i, op = 1, K = k;
				while(j){
					pair<int, int> pii = pre[j][op][K];
					
					int len = j - pii.first - 1;
					j = pii.first; op = pii.second;
					K -= val[len];
					
					for(int qwq = 1; qwq <= len; qwq++) dq.push_front(0);
					if(j) dq.push_front(1);
					else dq.push_front(0);
				}
				
				for(auto it : dq) cout << it;
				cout << "\n";
				return ;
			}
			for(int op = 0; op < 2; op++){
				for(int j = 0; j <= k; j++){
					if(dp[i][op][j]){
						dp[i + 1][op][j] = 1;
						pre[i + 1][op][j] = make_pair(i, op);
						
						for(int len = 1; len + i <= 500; len++){
							if(j + val[len] > k) break;
							dp[i + len + (i != 0)][(op | (len >= n))][j + val[len]] = 1;
							pre[i + len + (i != 0)][(op | (len >= n))][j + val[len]] = make_pair(i, op);
						}
					}
				}
			}
		}
		cout << "Impossible\n";
		return ;
	} else {
		for(int len = n; len <= 2000; len++){
			for(int i = 1; i <= len; i++) res[i] = 0, tag[i] = 0;
			
			int qwq = len * (len + 1) / 2 - k;
			if(qwq <= (1 + len - n + 1) * (len - n + 1) / 2 && qwq > 0){
//				cout << "??? " << len << "\n";
				for(int j = len - n + 1; j >= 1; j--){
					if(qwq >= j){
						int x = len + 1 - j;
						tag[x - n + 1] = 1;
						
						qwq -= j;
					}
				}
				
				for(int j = 1; j <= len - n + 1; j++){
					if(tag[j]){
						for(int k = j; k <= j + n - 1; k++) res[k] = 1;
					}
				}
				
				for(int i = 1; i <= len; i++) cout << res[i];
				cout << "\n";
				return ;
			}
		}
		cout << "Impossible\n";
		return ;
	}
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	int t;
	cin >> c >> t;
	while(t--) solve();
	return 0;
}
