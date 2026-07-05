#include <iostream>
#include <cstring>
#include <algorithm>
#include <queue>
#include <ctime>
#define int long long
#define x first
#define y second
using namespace std;
typedef pair<int, int> PII;
const int N = 2010, M = 70, mod = 998244353;
bool Mst;
int n, k, Dep;
bool ok;
string s, t;
void dfs(int u) {
	if(ok) return ;
	if(u > Dep) {
		bool flg = 0;
		for(int i = 0; i < t.size(); i ++) {
			if(t.substr(i, s.size()) == s) {
				flg = 1;
				break;
			}
		}
		if(!flg) return ;
//		cout << Dep << ' ' << u << ' '<< t << '\n';
		int cnt = 0;
		for(int i = 0; i < t.size(); i ++) {
			string tmp = "";
			for(int j = i; j < t.size(); j ++) {
				tmp += t[j];
				if(tmp < s) cnt ++;
				else break;
			}
		}
		if(cnt == k) {
			cout << t << '\n';
			ok = 1;
		}
		return ;
	}
	t += '0';
	dfs(u + 1);
	t.pop_back();
	t += '1';
	dfs(u + 1);
	t.pop_back();
}
void work13() { // clear!!!
	cin >> n >> k;
	cin >> s;
	ok = 0;
	for(Dep = s.size(); Dep <= 15; Dep ++) {
		dfs(1);
		if(ok) break;
	}
	if(!ok) {
		cout << "Impossible\n";
	}
}
string min(string a, string b) {
	if(a[0] == '$') return b;
	if(b[0] == '$') return a;
	return (a.size() < b.size() ? a : b);
}
namespace sub0 {
	string f[N][N][2];
	void main() {
		cin >> n >> k >> s;
		for(int i = 0; i <= k; i ++) 
			for(int j = 0; j <= k; j ++) f[i][j][0] = f[i][j][1] = '$';
		f[0][0][0] = "";
		string ans = "$";
		for(int j = 0; j <= k; j ++) {
			for(int i = k; i >= 0; i --) {
				for(int o = 0; o < 2; o ++) {
					if(f[i][j][o][0] == '$') continue;
					f[0][j][o] = min(f[0][j][o], f[i][j][o] + '1');
					f[i + 1][j + min(n - 1, i + 1)][o | (i + 1 >= n)] = min(f[i + 1][j + min(n - 1, i + 1)][o | (i + 1 >= n)], f[i][j][o] + '0');
				}
			}
		}
		for(int i = 0; i <= k; i ++) ans = min(ans, f[i][k][1]);
		if(ans[0] == '$') cout << "Impossible\n";
		else cout << ans << '\n';
	}
}
namespace sub1 {
	string f[60][M][N][2];
	void main() {
		cin >> n >> k >> s;
		for(int i = 0; i <= n; i ++) 
			for(int j = 0; j < M; j ++) 
				for(int t = 0; t <= k; t ++)
					f[i][j][t][0] = f[i][j][t][1] = '$';
		f[0][0][0][0] = "";
		string ans = "$";
		for(int j = 0; j < M; j ++) {
			for(int t = 0; t <= k; t ++) {
				for(int i = n; i >= 0; i --) {
					for(int o = 0; o < 2; o ++) {
						if(f[i][j][t][o][0] == '$') continue;
						f[0][j + 1][t + j + 1][o] = min(f[0][j + 1][t + j + 1][o], f[i][j][t][o] + '0');
						int atri = i + 1 >= n;
						f[min(i + 1, n)][j + 1 - atri][t + j + 1 - atri][o | atri] = min(
						f[min(i + 1, n)][j + 1 - atri][t + j + 1 - atri][o | atri], f[i][j][t][o] + '1');
					}
				}
			}
		}
		for(int i = 0; i <= n; i ++) for(int j = 0; j < M; j ++)
			ans = min(ans, f[i][j][k][1]);
//		cout << f[0][58][1939][1] << '\n';
		if(ans[0] == '$') cout << "Impossible\n";
		else cout << ans << '\n';
	}
}

bool Med;
signed main() {
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	clock_t stt = clock();
	cerr << abs(&Mst - &Med) / 1048576. << "Mb\n";
	ios::sync_with_stdio(0), cin.tie(0);
	int c, T; cin >> c >> T;
	while(T --) {
		if(c <= 3) work13();
		else if(c <= 6) {
			sub0::main();
		}
		else {
			sub1::main();
		}
	}
	cerr << (1.0 * clock() - stt) / CLOCKS_PER_SEC << "s\n";
	return 0;
}
