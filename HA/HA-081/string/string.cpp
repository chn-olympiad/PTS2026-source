/*
 * 问：在长度为 n 的串中，能找到几个长度不超过 m 的子串？
 * (2 * n - m + 1) * m / 2.
 * 
 * 考虑搞一个序列 num。在 i <= n - 1 时，num[i] = (1 + i) * i / 2; 在 i >= n
 * 时，num[i] = (2 * i - n + 2) * (n - 1) / 2.
 * 
 * 我的脑子真的是糊了，刚才使用了错误的的贪心策略。
 * */

#include <bits/stdc++.h>
typedef long long ll;
const int INF = 0x3f3f3f3f, _INF = 0xc0c0c0c0;
const ll LLINF = 0x3f3f3f3f3f3f3f3f, _LLINF = 0xc0c0c0c0c0c0c0c0;

const int N = 210, K = 3010;
int c, T, n, k;
int num[(int)1e5+10];

void solve() {
	int n, k;
	std::cin >> n >> k;
	std::string s;
	std::cin >> s;
	
	// 枚举长度
	for (int len = 0; len <= 15 - n; len++) {
		// 枚举串
		for (int i = 0; i < (1 << len); i++) {
			std::string t;
			for (int b = 0; b < len; b++) {
				t.push_back('0' + ((i >> b) & 1));
			}
			// 枚举插入位置
			for (int j = 0; j <= n; j++) {
				std::string r = s.substr(0, j) + t + s.substr(j);
				ll cnt = 0;
				for (int l = 0; l < r.size(); l++) {
					bool ok = true;
					for (int R = l; R < r.size(); R++) {
						if (r.substr(l, R - l + 1) < s) {
							cnt++;
							//std::cerr << l << ' ' << R << ' ' << r.substr(l, R - l + 1) << '\n';
						}
						if (cnt > k) {
							ok = false;
							break;
						}
					}
					if (!ok) break;
				}
				if (cnt == k) {
					std::cout << r << '\n';
					return;
				}
			}
		}
	}
	std::cout << "Impossible\n";
}

void solveA() {
	int n, k;
	std::cin >> n >> k;
	std::string s;
	std::cin >> s;
	
	for (int i = 1; i <= n - 1; i++) {
		num[i] = (1 + i) * i / 2;
	}
	
	if (num[n - 1] > k) {
		std::cout << "Impossible\n";
		return;
	}
	
	int up = n;
	while (true) {
		int x = (2 * up - n + 2) * (n - 1) / 2;
		if (x > k) break;
		num[up] = x;
		up++;
	}
	std::vector<int> ans;
	std::string t;
	int mn = INF;
	int oriK = k;
	for (int w = 0; w <= 5; w++) {
		int tim = 0, len = 0;
		std::vector<int> tmpAns;
		k = oriK;
		while (k > 0) {
			auto it = std::prev(std::upper_bound(num+1, num+up, k));
			int pos = it - num;
			if (tim == 0) pos -= w;
			//std::cerr << (it - num) - w * (tim == 0) << '\n';
			//int pos = std::max(1, int((it - num) - w * (tim == 0)));
			//if (tim == 0) std::cerr << pos << '\n';
			int d = num[pos];
			k -= d;
			tmpAns.push_back(pos);
			if (tim > 0) len++;
			len += pos;
			tim++;
		}
		//std::cerr << len << '\n';
		if (len < mn && !tmpAns.empty()) {
			//std::cerr << "ok\n";
			mn = len;
			ans = tmpAns;
		}
	}
	//std::cerr << (ans.empty()) << '\n';
	for (int i = 0; i < (int)ans.size(); i++) {
		for (int j = 1; j <= ans[i]; j++) t.push_back('0');
		if (i != int(ans.size()) - 1) t.push_back('1');
	}
	std::cout << t << '\n';
}

int main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	std::ios::sync_with_stdio(false); std::cin.tie(0);
	std::cin >> c >> T;
	if (4 <= c && c <= 6) {
		while (T--) solveA();
	} else {
		while (T--) solve();
	}
	return 0;
}
