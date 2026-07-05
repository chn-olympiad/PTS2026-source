//SN-1002
#include <bits/stdc++.h>
#define int long long
using namespace std;
namespace Qaaxaap {
int rnk[505050];
vector<string> mk;
void work() {
	int c, t;
	cin >> c >> t;
	if (c <= 3) {
		queue<string> st;
		st.push("");
		for (int i = 1; i <= 15; i++) {
			while (st.front().size() < i) {
				string fr = st.front();
				st.pop();
				mk.push_back(fr + "0");
				mk.push_back(fr + "1");
				st.push(fr + "0");
				st.push(fr + "1");
			}
		}
		sort(mk.begin(), mk.end());
		for (int i = 0; i < mk.size(); i++) {
			string tmp = mk[i];
			int nm = 0;
			for (char c : tmp) {
				nm <<= 1;
				nm += c - '0' + 1;
			}
			rnk[nm] = i;
		}
	}
	while (t--) {
		int n, k;
		cin >> n >> k;
		string s;
		cin >> s;
		if (c > 3) {
			cout << "Impossible" << endl;
			continue;
		}
		if (c <= 3) {
			string out = "Impossible";
			int rks = 0;
			for (char tmp : s) {
				rks <<= 1;
				rks += 1 + tmp - '0';
			}
			rks = rnk[rks];
			for (int i = 0; i < mk.size(); i++) {
				bool flag = 0;
				for (int l = 0; l <= mk[i].size() - s.size(); l++) {
					bool p = 1;
					for (int k = 0; k < s.size(); k++) {
						if (mk[i][l + k] != s[k]) {
							p = 0;
							break;
						}
					}
					if (p) {
						flag = 1;
						break;
					}
				}
				if (flag) {
					int ct = 0;
					for (int l = 0; l < mk[i].size(); l++) {
						int num = 0;
						for (int r = l; r < mk[i].size(); r++) {
							num <<= 1;
							num += 1 + mk[i][r] - '0';
							if (rnk[num] < rks) {
								ct++;
							}
						}
					}
					if (ct == k) {
						if (out[0] == 'I' || out.size() > mk[i].size()) {
							out = mk[i];
						}
					}
				}
			}
			cout << out << endl;
		}
	}
}
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	return Qaaxaap::work(), 0;
}
