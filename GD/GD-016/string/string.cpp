#include <bits/stdc++.h>
using namespace std;
int n, K, T, c, trs[205][2][3], ne[205], sm[205];
string s;
struct tp{
	int s;
	short c1;
	unsigned char c2, c3, c4;
	bool id;
} dp[3005][205][81][2];
void chk(tp &x, int c1, int c2, int c3, int c4, int c){
	if(x.s > dp[c1][c2][c3][c4].s + 1) x.s = dp[c1][c2][c3][c4].s + 1, x.c1 = c1, x.c2 = c2, x.c3 = c3, x.c4 = c4, x.id = c;
}
void wrk(int c1, int c2, int c3, int c4){
	if(c1 == 0 && c2 == 0 && c3 == 0 && c4 == 0) return ;
	auto w = dp[c1][c2][c3][c4];
	wrk(w.c1, w.c2, w.c3, w.c4);
	cout << w.id;
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> T;
	while(T--){
		cin >> n >> K >> s;
		s = '#' + s + '#';
		ne[1] = 0;
		for(int i = 0; i <= K; i++)
			for(int j = 0; j <= n; j++)
				for(int k = 0; k <= 80; k++) for(int o: {0, 1}) dp[i][j][k][o] = {(int)1e9, 0, 0, 0, 0};
		for(int i = 2, j = 0; i <= n; i++){
			while(j && s[j + 1] != s[i]) j = ne[j];
			if(s[j + 1] == s[i]) j++;
			ne[i] = j;
		}
		for(int i = 0; i <= n; i++) for(char c: {'0', '1'}){
			int t = i;
			while(s[t + 1] != c && t) t = ne[t];
			if(s[t + 1] == c) t++;
			trs[i][c - '0'][0] = t; 
			string T = s.substr(1, i) + c;
			for(int j = 1; j <= i + 1 - t; j++){
				string t = T.substr(j - 1);
				if(t < s.substr(1, n)) trs[i][c - '0'][1]++;
				for(int k = 0, fl = 0; k < t.size(); k++){
					if(t[k] < s[k + 1]) fl = 1;
					if(!fl && (k >= n - 1 || t[k] > s[k + 1])) break;
					trs[i][c - '0'][2]++;
				}
			}
		}
		for(int i = 1; i <= n; i++)
			for(int j = i; j <= n; j++)
				if(s.substr(i, j - i + 1) < s.substr(1, n)) sm[j]++;
		for(int j = 1; j <= n; j++) sm[j] += sm[j - 1];
		dp[0][0][0][0] = {0, 0, 0, 0, 0, 0};
		for(int i = 0; i < K; i++)
			for(int j = 0; j <= n; j++) if(sm[j] + i <= K)
				for(int k = 0; k <= 80; k++) for(int o: {0, 1}) if(dp[i][j][k][o].s < 1e8) 
					for(int c: {0, 1}) if(i + trs[j][c][2] + k <= K)
						chk(dp[i + trs[j][c][2] + k][trs[j][c][0]][k + trs[j][c][1]][(trs[j][c][0] == n) || o], i, j, k, o, c);
		int ans = 1e9;
		for(int i = 0; i <= n; i++) if(K >= sm[i]) for(int j = 0; j <= 80; j++) ans = min(ans, dp[K - sm[i]][i][j][1].s);
		if(ans == 1e9) cout << "Impossible\n";
		else{
			[&]{
				for(int i = 0; i <= n; i++) if(K >= sm[i]) for(int j = 0; j <= 80; j++) if(ans == dp[K - sm[i]][i][j][1].s) return wrk(K - sm[i], i, j, 1);
			}();
			cout << '\n';
		}
		memset(sm, 0, sizeof sm);
		memset(ne, 0, sizeof ne);
		memset(trs, 0, sizeof trs);
	}
	return 0;
}
