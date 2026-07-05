#include <bits/stdc++.h>
using namespace std;
bool M1;
const int N = 2010;
int c, tst, n, k, len, S[N], T[N];
int check(int n, int len, int k){
	int cnt = 0;
	bool flag = false;
	for (int i = 1; i <= len; i++){
		int typ = 0;
		for (int j = i; j <= len; j++){
			if (j - i + 1 > n){
				if (! typ) typ = 2; cnt += typ == 1;
				continue;
			}
			if (typ) cnt += typ == 1;
			else if (S[j - i + 1] == T[j]) cnt += j - i + 1 != n, flag |= j - i + 1 == n;
			else typ = T[j] < S[j - i + 1] ? 1 : 2, cnt += typ == 1;
		}
	}
	// cerr << cnt << endl;
	if (cnt != k) return 0;
	if (! flag) return 1;
	return 2;
}
namespace BF{
	void solve(){
		cin >> n >> k;
		for (int i = 1; i <= n; i++){
			char ch; cin >> ch, S[i] = ch - '0' ;
		}
		for (len = 1; len <= 15; len++){
			for (int i = 0; i < (1 << len); i++){
				for (int j = 1; j <= len; j++){
					T[j] = (i >> (j - 1) & 1);
				}
				if (check(n, len, k) == 2){
					for (int j = 1; j <= len; cout << T[j ++] ) ;
					cout << endl;
					return;
				}
			}
		}
		if (len == 16){
			len = - 1, cout << "Impossible\n" ;
		}
	}
}
namespace B{
	const int inf = 1e9;
	int pre[N], used[N], dp[N];
	void solve(){
		cin >> n >> k, len = 0;
		for (int i = 1; i <= n; i++){
			char ch; cin >> ch, S[i] = ch - '0' ;
		}
		if (n == 1){
			if (! k)	T[len = 1] = 0, cout << "0\n" ;
			else len = - 1, cout << "Impossible\n" ;
			return;
		}
		pre[0] = - 1, dp[0] = 0;
		for (int i = 1; i <= k; pre[i] = - 1, dp[i] = inf, ++ i ) ;
		for (int i = 1; i <= 2000; i++){
			int cnt = (min(i, n - 1) + 1) * min(i, n - 1) / 2 + max(0, i - n + 1) * (n - 1);
			if (cnt > k){
				if (n >= i) return len = - 1, cout << "Impossible\n", void();
				break;
			}
			for (int j = cnt; j <= k; j++){
				if (dp[j - cnt] + i + 1 < dp[j]) dp[j] = dp[j - cnt] + i + 1, used[j] = i, pre[j] = j - cnt;
			}
		}
		len = 0;
		int maxn = 0, tk = k;
		while (tk > 0){
			maxn = max(maxn, tk - pre[tk]);
			for (int i = 1; i <= used[tk]; T[++ len] = 0, ++ i ) ;
			T[++ len] = 1, tk = pre[tk];
		}
		-- len;
		if (maxn < n){
			len = 0;
			for (int i = 1; i <= n; T[++ len] = 0, ++ i ) ;
			T[++ len] = 1, tk = k - n;
			while (tk > 0){
				for (int i = 1; i <= used[tk]; T[++ len] = 0, ++ i ) ;
				T[++ len] = 1, tk = pre[tk];
			}
			-- len;
		}
		for (int i = 1; i <= len; cout << T[i ++] ) ;
		cout << endl;
	}
}
namespace C{
	const int inf = 1e9;
	int dp[N][110][2][2];
	array<int, 4> pre[N][110][2][2];
	void solve(){
		cin >> n >> k, len = 0;
		for (int i = 1; i <= n; i++){
			char ch; cin >> ch, S[i] = ch - '0' ;
		}
		for (int i = 0; i <= 2000; i++){
			for (int j = 0; j <= 100; j++) for (int x : {0, 1}) for(int y : {0, 1}) dp[i][j][x][y] = inf;
		}
		dp[0][0][0][0] = dp[0][0][1][0] = 0;
		for (int i = 0; i <= 2000; i++){
			for (int j = 0; j <= 100; j++){
				for (int y : {0, 1}) for (int x = 1; j + x <= 100; x++){
					if (dp[i][j][0][y] != inf){
						int nxi = i + j * x + (min(x, n - 1) + 1) * min(x, n - 1) / 2 + max(0, x - n + 1) * (n - 1);
						int nxj = j + min(n - 1, x);
						if (nxi > 2000 || nxj > 100) continue;
						int nxy = y | (x >= n);
						if (dp[i][j][0][y] + x < dp[nxi][nxj][1][nxy]){
							dp[nxi][nxj][1][nxy] = dp[i][j][0][y] + x, pre[nxi][nxj][1][nxy] = {i, j, x, y};
						}
					}
					if (dp[i][j][1][y] != inf){
						int nxi = i + j * x + x * (x + 1) / 2;
						int nxj = j + x;
						if (nxi > 2000 || nxj > 100) continue;
						if (dp[i][j][1][y] + x < dp[nxi][nxj][0][y]){
							dp[nxi][nxj][0][y] = dp[i][j][1][y] + x, pre[nxi][nxj][0][y] = {i, j, x, y};
						}
					}
				}
			}
		}
		len = inf;
		int ki = k, kj = - 1, opx = - 1, opy = 1;
		for (int j = 0; j <= 100; j++) for (int x : {0, 1}){
			if (dp[k][j][x][1] < len) len = dp[k][j][x][1], kj = j, opx = x;
		}
		if (len == inf) return len = - 1, cout << "Impossible\n", void();
		int cnt = 0;
		while (ki){
			int li = pre[ki][kj][opx][opy][0];
			int lj = pre[ki][kj][opx][opy][1];
			int x = pre[ki][kj][opx][opy][2];
			opy = pre[ki][kj][opx][opy][3];
			for (int i = 1; i <= x; i++) T[++ cnt] = opx;
			ki = li, kj = lj, opx ^= 1;
		}
		reverse(T + 1, T + cnt + 1);
		for (int i = 1; i <= cnt; cout << T[i ++] ) ;
		cout << endl; 
	}
}
void solve(){
	if (c <= 3) BF::solve();
	else if (c <= 6) B::solve();
	else if (c <= 9) C::solve();
}
namespace Checker{
	int Ans[] = {63,56,63,-1,49} ;
	void Test(int testcase){
		if (len == - 1){
			if (Ans[testcase] == - 1){
				cerr << "Testcase ID: " << testcase << endl;
				cerr << "OK! \n" ;
			}else{
				cerr << "Testcase ID: " << testcase << endl;
				cerr << "Wrong Answer: there should be a solution! \n" ;
				exit(0);
			}
			return;
		}
		if (len > Ans[testcase]){
			cerr << "Testcase ID: " << testcase << endl;
			cerr << "Wrong Answer: t is too long! \n" ;
			exit(0);
		}
		if (! check(n, len, k)){
			cerr << "Testcase ID: " << testcase << endl;
			cerr << "Wrong Answer: the number of qualified substrings doesn't euqal " << k << endl;
			exit(0);
		}
		if (check(n, len, k) == 1){
			cerr << "Testcase ID: " << testcase << endl;
			cerr << "Wrong Answer: s is not a substring of t" << endl;
			exit(0);
		}
		cerr << "Testcase ID: " << testcase << endl;
		cerr << "OK! \n" ;
	}
}
bool M2;
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cerr << 1.0 * fabs(&M1 - &M2) / 1024 / 1024 << " MB\n" ;
	cin >> c >> tst;
	for (int _ = 0; _ < tst; _++){
		solve();
		// Checker::Test(_);
	}
	// cerr << "Accepted! \n" ; 
	cerr << 1000 * clock() / CLOCKS_PER_SEC << " MS\n" ;
	return 0;
}
// string1: 2,-1,4,6,6
// string2: 341,-1,402,-1,-1
// string3: 63,56,63,-1,49