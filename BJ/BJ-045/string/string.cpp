#include <bits/stdc++.h>
using namespace std;
int C, T, n, k, son[1005][2], fw[1005], dep[1005];
// char dp[205][2][55][75][2005];
int dis[2/*got*/][205/*match*/][80/*free*/][3005/*ls*/];
int pre[2][205][80][3005]; // got << 28 | match << 20 | free << 13 | ls << 1 | char
string s;
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	// memset(dp, 0, sizeof(dp));
	// cout << (sizeof(dp) >> 20);
	// cout << ((sizeof(pre) + sizeof(dis)) >> 20) << endl;
	cin >> C >> T;
	while (T--) {
		// memset(dp, 0, sizeof(dp));
		memset(dis, -1, sizeof(dis));
		memset(fw, 0, sizeof(fw));
		memset(son, 0, sizeof(son));
		memset(dep, 0, sizeof(dep));
		cin >> n >> k >> s;
		s = '#' + s;
		son[0][s[1] - '0'] = 1;
		son[0]['1' - s[1]] = 0;
		for (int i = 1; i < n; i++) {
			fw[i + 1] = son[fw[i]][s[i + 1] - '0'];
			son[i][s[i + 1] - '0'] = i + 1;
			son[i]['1' - s[i + 1]] = son[fw[i]]['1' - s[i + 1]];
		}
		son[n][0] = son[fw[n]][0];
		son[n][1] = son[fw[n]][1];
		for (int i = 1; i <= n; i++) {
			dep[i] = dep[fw[i]] + 1;
		}
		// cout << "query " << n << ' ' << k << ' ' << s << endl;
		// for (int i = 1; i <= n; i++) {
			// cout << "string " << i << ' ' << fw[i] << ' ' << son[i][0] << ' ' << son[i][1] << ' ' << dep[i] << endl;
		// }
		// dep[0] = 1;
		dis[0][0][0][0] = 0;
		queue<tuple<int, int, int, int> > q;
		q.push({0, 0, 0, 0});
		tuple<int, int, int, int> ans = {-1, -1, -1, -1};
		while (!q.empty()) {
			tuple<int, int, int, int> tmpfront = q.front();
			q.pop();
			int got = get<0>(tmpfront);
			int match = get<1>(tmpfront);
			int free = get<2>(tmpfront);
			int ls = get<3>(tmpfront);
			// cout << got << ' ' << match << ' ' << free << ' ' << ls << " dis=" << dis[got][match][free][ls] << endl;
			if (got && ls == k) {
				ans = tmpfront;
				break;
			}
			for (char i = '0'; i <= '1'; i++) {
				int new_got = got;
				int new_match = son[match][i - '0'];
				int new_free = free;
				int new_ls = ls;
				if (s[match + 1] == i) {
					if (match + 1 == n) {
						new_got = 1; // new_got 处理结束
						new_match = fw[n]; // new_match 处理结束
						if (i == '0') new_free--;
					}
				}
				// 统计新的 free
				if (i == '0') {
					new_free += dep[match] + 1 - dep[new_match];
					// cout << "new_free += " << dep[match] << "+1-" << dep[new_match] << endl;
				}
				// 统计新的 ls
				new_ls += new_free;
				new_ls += dep[new_match];
				// cout << "add " << i << " => " << new_got << " " << new_match << ' ' << new_free << ' ' << new_ls << endl;
				if (new_free > 80 || new_ls > k) continue;
				if (!~dis[new_got][new_match][new_free][new_ls]) {
					q.push({new_got, new_match, new_free, new_ls});
					dis[new_got][new_match][new_free][new_ls] = dis[got][match][free][ls] + 1;
					pre[new_got][new_match][new_free][new_ls] = (got << 28 | match << 20 | free << 13 | ls << 1 | (i - '0'));
				}
			}
		}
		if (get<0>(ans) == -1) {
			cout << "Impossible" << endl;
			continue;
		}
		string ansans;
		while (get<0>(ans) || get<1>(ans) || get<2>(ans) || get<3>(ans)) {
			int p = pre[get<0>(ans)][get<1>(ans)][get<2>(ans)][get<3>(ans)];
			// cout << get<0>(ans) << ' ';
			// cout << get<1>(ans) << ' ';
			// cout << get<2>(ans) << ' ';
			// cout << get<3>(ans) << " => ";
			ansans.push_back('0' + p % 2);
			int new0 = p >> 28;
			int new1 = (p >> 20) & 255;
			int new2 = (p >> 13) & 127;
			int new3 = (p >> 1) & 4095;
			ans = {new0, new1, new2, new3};
			// cout << get<0>(ans) << ' ';
			// cout << get<1>(ans) << ' ';
			// cout << get<2>(ans) << ' ';
			// cout << get<3>(ans) << endl;
		}
		reverse(ansans.begin(), ansans.end());
		cout << ansans << endl;
	}
	return 0;
}

/*

恰好 k 是什么意思？建立一个什么自动机然后 DP？
把 kmp 跑出来，我的 DP 需要记录：
free 代表前面已经有几个后缀小于目标了 O(sqrt k)
长度 O(ans)
当前的最大的与目标的匹配 O(n)
前面是否已经匹配完了 0/1
已经有的答案大小 O(k)

对于前面的所有后缀，只有三种情况：
被记录进入 free
>=目标，被击杀
是目标的严格的前缀，可以证明这是 kmp fail 树上的一个链

针对加入的字符的大小、目标匹配位置、目标第一个字符处理新的每一个维度的大小
转移 O(1)
状态数 O(ans*n*k*sqrt k) 感觉很对。如果 ans=O(n) 那么有 ? 分。

ans 可以被 s='00' 卡成 O(k)，所以得优化 DP
把 DP 后若干维的转移建图？问题变成了从一个源点走到一个节点集合的边权和恰好为 k 的最短路，这样就可以把第一维删掉了，成为一个；最短路记录的 dis。
感觉很对！之后就是跑一个 bfs。

游记：
0:10 想出 T1 一大托的做法。
1:忘了 写完
1:30 调过全部大样例，瓶颈带一个逆元的 log，希望别卡别卡别卡
2:10 想出复杂度玄学的 T2 暴力 DP
2:30 假了
2:40 玄学优化感觉假不了了
3:30 过样例

*/
