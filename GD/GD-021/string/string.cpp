#include <bits/stdc++.h>
using namespace std;
const int maxn = 505, N = 80;
int dp[N + 5][205][3005][2]; // 有多少个好位置，目前匹配到多少位，有多少个好串，是否存在一个 s 
int n, k; string s; int nxt[maxn], trans[maxn][2];
int coef[maxn][2], tv[maxn][2], val[maxn][2]; // 分别代表好位置个数，和好串个数。如果直接在这里结束，会产生多少个 
void prepare() {
	nxt[0] = 1;
	int i = 1, j = 0;
	while(i < n) {
		if(s[i + 1] == s[j + 1])
			nxt[++i] = ++j;
		else if(j)
			j = nxt[j];
		else
			nxt[++i] = 0;
	}
	trans[0][s[1] - '0'] = 1, trans[0][1 - ((s[1] - '0'))] = 0;
	for (int i = 1; i < n; i++) {
		trans[i][s[i + 1] - '0'] = i + 1;
		trans[i][1 - (s[i + 1] - '0')] = trans[nxt[i]][1 - (s[i + 1] - '0')];
	//	cout << trans[i][0] << " " << trans[i][1] << endl;
	}
//	cout << trans[0][0] << " " << nxt[1] << endl;
	trans[n][0] = trans[nxt[n]][0], trans[n][1] = trans[nxt[n]][1];
	for (int i = 1; i <= n; i++) {
		// [2, i - trans[i][0 / 1] - 1] 部分已经判别出大小
		for (int t = 0; t <= 1; t++) {
			tv[i][t] = i - (i == n); coef[i][t] = 0; val[i][t] = 0;
		//	cout << tv[i] << endl;
			for (int j = 2; j <= min(i, i - trans[i][t] + 1); j++) {
				int f = 0;
				for (int k = 1; j + k - 1 <= i; k++) {
					if(s[k] == s[j + k - 1]) {
						tv[i][t]++; //还没确定，但是这个串确实比他优
					}
					else if(s[k] < s[j + k - 1]) {
					//	tv[i][t] += k - 1;
						f = 1;
						break; // 确定了，后面不会比他优
					}
					else {
						f = 1;
						tv[i][t] += i - j + 1 - k + 1, coef[i][t]++; //确定了小，后面都会产生贡献，当前为 [j, i] 
						break;
					}
				}
				if(!f)
					if(!t)
						coef[i][t]++;
				//if(i == 7)
				//	cout << j << " " << tv[i][t] << " " << coef[i][t] << "Asdfadf" << endl;
			}
			for (int j = 1; j <= i; j++) {
				for (int k = 1; j + k - 1 <= i; k++) {
					if(s[k] == s[j + k - 1])
						val[i][t]++;
					else if(s[k] < s[j + k - 1])
						break;
					else {
						val[i][t] += i - j + 1 - k + 1;
						break;
					}
				}
			}
			if(i == n)
				val[n][t]--;
//			if(trans[i][t] == 0 && tv[i][t] != val[i][0])
//				cout << tv[i][t] << " " << val[i][0] << endl;
//			cout << i << " " << t << " " << val[i][t] << " " << coef[i][t] << " " << tv[i][t] << endl;
		}
	}
//	cout << val[n][0] << " " << coef[n][0] << endl; 
//	val[0][0] = 1;
}
struct node {
	short x, y, z;
	bool f;
	bool f1;
	node(int X, int Y, int Z, bool F, bool F1) {
		x = X, y = Y, z = Z, f = F, f1 = F1;
	}
	node() {
		x = y = z = f = f1 = 0;
	}
} pre[N + 5][205][3005][2];
//string tp[105][105][205][2];
void bfs() {
	queue<node> q; dp[0][0][0][0] = 0;
	q.push(node{0, 0, 0, 0, 0});
	node ans = {-1, -1, -1, 0, 0};
	while(!q.empty()) {
		node t = q.front(); q.pop();
		if(k == t.z + val[t.y][0] && t.f) {
			ans = t;
			break;
		}
		if(k < t.z + val[t.y][0])
			continue;
		// 加0
		t.f1 = 0;
		if(trans[t.y][0] <= t.y) {
			node r = node(t.x + coef[t.y][0] + (t.y != n), trans[t.y][0], t.z + tv[t.y][0] + t.x + coef[t.y][0] + (t.y != n), t.f, 0);
			if(t.y && trans[t.y][0] == 0)
				r.z++, r.x++;
			if(r.x <= N && t.z + tv[t.y][0] + t.x + coef[t.y][0] + (t.y != n) <= k && dp[r.x][r.y][r.z][r.f] > dp[t.x][t.y][t.z][t.f] + 1) {
				q.push(r), dp[r.x][r.y][r.z][r.f] = dp[t.x][t.y][t.z][t.f] + 1, pre[r.x][r.y][r.z][r.f] = t;
		//		tp[r.x][r.y][r.z][r.f] = tp[t.x][t.y][t.z][t.f] + '0';
			}
		}
		else {
			node r = node(t.x, t.y + 1, t.z + t.x, t.f || (t.y + 1 == n), 0);
			if(t.z + t.x <= k && r.x <= N && dp[r.x][r.y][r.z][r.f] > dp[t.x][t.y][t.z][t.f] + 1) {
				q.push(r), dp[r.x][r.y][r.z][r.f] = dp[t.x][t.y][t.z][t.f] + 1, pre[r.x][r.y][r.z][r.f] = t;
		//		tp[r.x][r.y][r.z][r.f] = tp[t.x][t.y][t.z][t.f] + '0';
			}
		}
		t.f1 = 1;
		// 加1
		if(trans[t.y][1] <= t.y) {
			node r = node(t.x + coef[t.y][1], trans[t.y][1], t.z + tv[t.y][1] + t.x + coef[t.y][1], t.f, 1);
			if(t.z + tv[t.y][1] + t.x + coef[t.y][1] <= k && r.x <= N && dp[r.x][r.y][r.z][r.f] > dp[t.x][t.y][t.z][t.f] + 1) {
				q.push(r), dp[r.x][r.y][r.z][r.f] = dp[t.x][t.y][t.z][t.f] + 1, pre[r.x][r.y][r.z][r.f] = t;
		//		tp[r.x][r.y][r.z][r.f] = tp[t.x][t.y][t.z][t.f] + '1';
			}
		}
		else {
			node r = node(t.x, t.y + 1, t.z + t.x, t.f || (t.y + 1 == n), 1);
			if(t.z + t.x <= k && r.x <= N && dp[r.x][r.y][r.z][r.f] > dp[t.x][t.y][t.z][t.f] + 1) {
				q.push(r), dp[r.x][r.y][r.z][r.f] = dp[t.x][t.y][t.z][t.f] + 1, pre[r.x][r.y][r.z][r.f] = t;
		//		tp[r.x][r.y][r.z][r.f] = tp[t.x][t.y][t.z][t.f] + '1';
			}
		} 
	}
	if(ans.x == -1) {
		cout << "Impossible" << endl;
		return ;
	}
///	cout << tp[ans.x][ans.y][ans.z][ans.f] << endl;
//	cout << dp[ans.x][ans.y][ans.z][ans.f] << " " << ans.x << " " << ans.y << " " << ans.z << " " << ans.f << endl;
	string t;
	while(ans.x >= 0 && dp[ans.x][ans.y][ans.z][ans.f]) {
		t += char(pre[ans.x][ans.y][ans.z][ans.f].f1 + '0');
	//	cout << ans.x << " " << ans.y << " " << ans.z << " " << ans.f << "debug " << ans.f1 << " " << t << endl;
		ans = pre[ans.x][ans.y][ans.z][ans.f];
	}
	reverse(t.begin(), t.end());
	cout << t << endl;
//	t = "11111110";
	int rt = 0;
	s = s.substr(1, s.size() - 1);
	for (int i = 0; i < t.size(); i++) {
		string s1;
		for (int j = i; j < t.size(); j++) {
			s1 += t[j];
			if(s1 < s)
				rt++; 
//			else {
//				cout << s1 << " " << s << endl;
//			}
		}
	}
//	cout << rt << endl;
}
void solve() {
	cin >> n >> k >> s; s = ' ' + s;
	if(n == 1 && s[1] == '0') {
		cout << "Impossible" << endl;
		return ;
	}
	prepare();
	memset(dp, 0x3f, sizeof(dp));
	bfs();
}
int main() {
//	cout << (&ed - &st) / 1024 / 1024 * 4 << endl; 
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int T; cin >> T; cin >> T;
	while(T--)
		solve();
	return 0;
}
/*
0 1
4 17
1100
*/
