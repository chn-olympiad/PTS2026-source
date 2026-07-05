#include <bits/stdc++.h>
using namespace std;
const int N = 205;
int n, k;
string s, ans;
namespace sol1 {
	void dfs(string t) {
		if(!ans.empty()) return;
		if(t.size() > 15) return;
		if(t.size() >= s.size()) {
			bool ok = 0;
			for(int i = 0; i < t.size(); i++) {
				if(i+s.size()-1 == t.size())
					break;
				if(t.substr(i, s.size()) == s) {
					ok = 1;
					break;
				}
			}
			if(ok) {
				string tmp;
				int cnt = 0;
				for(int i = 0; i < t.size(); i++) {
					for(int j = i; j < t.size(); j++) {
						tmp = t.substr(i, j-i+1);
						if(tmp < s) cnt++;
					}
				}
				if(cnt == k) ans = t;
			}
		}
		dfs(t + '0');
		dfs(t + '1');
	}
	void work() {
		dfs("");
	}
}
namespace sol2 {
	int f[2005][2], lst1[2005][2], lst2[2005][2];
	int cal(int x) {
		int y = min(x, (int)s.size()-1);
		return (x+x-y+1)*y/2;
	}
	void work() {
		memset(f, 0x3f, sizeof f);
		memset(lst1, 0, sizeof lst1);
		memset(lst2, 0, sizeof lst2);
		f[0][0] = 0;
		for(int i = 1; cal(i) <= k; i++) {
			int l = cal(i), o = (i>=s.size());
			for(int j = 0; j+l <= k; j++) {
				for(int o2 = 0; o2 < 2; o2++) {
					if(f[j][o2]+i+1 < f[j+l][o|o2]) {
						f[j+l][o|o2] = f[j][o2]+i+1;
						lst1[j+l][o|o2] = i; 
						lst2[j+l][o|o2] = o2; 
					}
				}
			}		
		}
		if(f[k][1] > 1e8) return;
		int i = k, j = 1;
		vector<int> res;
		while(i) {
			res.emplace_back(lst1[i][j]);
			i -= cal(lst1[i][j]);
			j = lst2[i][j];
		}
		sort(res.begin(), res.end(), greater<int>());
		for(int i : res) {
			for(int j = 0; j < i; j++)
				ans += '0';
			ans += '1';
		}
		ans.pop_back(); 
	}
}
namespace sol3{
	void work() {
		
	}
}
int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, t;
	cin >> c >> t;
	while(t--) {
		cin >> n >> k;
		cin >> s;
		ans.clear();
		if(c <= 3) sol1::work();
		else if(c <= 6) sol2::work();
		else sol3::work();
		if(ans.empty())
			cout << "Impossible\n";
		else cout << ans << '\n';
	}
	return 0;
}
