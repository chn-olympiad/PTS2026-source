#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 5e3 + 5;
const int inf = 0x3f3f3f3f;

int n, k;
string s, res;
int dp[N], a[N], b[N];

bool dfs(int u, int dep, string t){
	if (u == dep){
		if (t.find(s) < t.size()){
			multiset<string> st; 
			for (int i = 0; i < t.size(); i++){
				string tmp = "";
				for (int j = i; j < t.size(); j++){
					tmp += t[j];
					st.insert(tmp);
				}
			}
			auto it = st.lower_bound(s);
			int sum = 0;
			while (it != st.begin()) sum += (*it < s), it--;
			sum += (*st.begin() < s);
			if (sum == k){
				res = t;
			}
			return sum == k;
		}
		return false;
	}
	
	if (dfs(u + 1, dep, t + '0')) return true;
	if (dfs(u + 1, dep, t + '1')) return true;
	return false;
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
			
	int id, T; cin >> id >> T;
	if (id <= 3){
		while (T--){
			cin >> n >> k;
			cin >> s;
			
			res = "";
			for (int i = s.size(); i <= 15; i++){
				if (dfs(0, i, "")) break; 
			}
			if (res.size()) cout << res << '\n';
			else cout << "Impossible" << '\n';
		}
		return 0;
	}
	
	if (id <= 6){
		while (T--){
			cin >> n >> k;
			cin >> s;
			if (k < n * (n - 1) / 2 - 1) cout << "Impossible" << '\n';
			else {
				k -= n * (n + 1) / 2 - 1;
				int cnt = 0;
				a[++cnt] = 1, b[cnt] = n - 1;
				for (int i = n - 1; i; i--) a[++cnt] = i + 1, b[cnt] = i * (i + 1) / 2;
				
				for (int i = 1; i <= k; i++) dp[i] = inf;
				dp[0] = 0;
				for (int i = 1; i <= cnt; i++){
					for (int j = b[i]; j <= k; j++)
						dp[j] = min(dp[j], dp[j - b[i]] + a[i]);
				}
				
				int now = k;
				for (int i = 1; i <= cnt; i++){
					while (now >= b[i] && dp[now - b[i]] + a[i] == dp[now]){
						now -= b[i];
						if (i == 1) s += '0';
						else {
							s += '1';
							for (int j = 1; j < a[i]; j++) s += '0'; 
						} 
					} 
				}
				cout << s << '\n';
			} 
		}
	}
	
	return 0;
}
