#include<bits/stdc++.h>
#define ll long long
#define F first
#define S second
#define pii pair<int, int>
#define vc vector
#define vci vc<int>
#define psb push_back
using namespace std;
struct A{
	int a, b, c;
};
struct B{
	short a;
	bool b;
	short c;
	bool d;
};
int n, k, c, t, a[2005], b[205];
int dp[2005][2];
bool f[105][2][2005][2];
B to[105][2][2005][2];
//bool f[2005][205][2];
A ls[2005][2];
string s, ans;
void dfs(A a){
	if(!a.a) return ;
	for(int i = 1; i <= ls[a.a][a.b].c; i++) ans += '0';
	ans += '1';
	dfs(ls[a.a][a.b]);
}
int get(int i, int j, int op){
	if(!op){
		return (j * 2 - i + 1) * i / 2;
	}
	if(i < n) return (j * 2 - i + 1) * i / 2;
	return (j * 2 - i * 2 + n) * (n - 1) / 2 + (i - n + 1) * (n - 1);
}
void cdfs(B a){
	if(!a.a) return ;
	B To = to[a.a][a.b][a.c][a.d];
	for(int i = 0; i < a.a - To.a; i++) ans += '0' + a.b;
	cdfs(To);
}
void slv(){
	cin >> n >> k >> s;
	if(c <= 3){
//		cout << "!!!" << endl;
		for(int l = 1; l <= 15; l++){
			for(int stt = 0; stt < (1 << l); stt++){
				string t = "";
				for(int i = 0; i < l; i++) t += ('0' + ((stt >> i) & 1));
				int cnt = 0, fl = 0;
				for(int i = 0; i < t.size(); i++)
					for(int j = i; j < t.size(); j++)
						if(t.substr(i, j - i + 1) < s) cnt++;
						else if(t.substr(i, j - i + 1) == s) fl = 1;
				if(fl && cnt == k){
					cout << t << endl;
					return ;
				}
			}
		}
		puts("Impossible");
		return ;
	}
	if(c <= 6){
		memset(dp, 0x3f, sizeof(dp));
		for(int i = 1; i <= 2000; i++){
			a[i] = 0;
			for(int j = 0; j < i; j++) a[i] += min(n - 1, i - j);
		}
		dp[0][0] = 0;
		for(int i = 1; i <= 2000; i++)
			for(int j = a[i]; j <= k; j++){
				if(dp[j - a[i]][0] + i + 1 < dp[j][0]){
					dp[j][0] = dp[j - a[i]][0] + i + 1;
					ls[j][0] = {j - a[i], 0, i};
				}
				if(dp[j - a[i]][1] + i + 1 < dp[j][1]){
					dp[j][1] = dp[j - a[i]][1] + i + 1;
					ls[j][1] = {j - a[i], 1, i};
				}
				if(i >= n)
					if(dp[j - a[i]][0] + i + 1 < dp[j][1]){
						dp[j][1] = dp[j - a[i]][0] + i + 1;
						ls[j][1] = {j - a[i], 0, i};
					}
			}
//		cout << a[403] << endl;
		if(dp[k][1] < 1e8) ans = "", dfs({k, 1, 0}), cout << ans.substr(0, ans.size() - 1) << endl;
		else puts("Impossible");
		return ;
	}
	memset(f, 0, sizeof(f));
	f[0][0][0][0] = f[0][1][0][0] = 1;
	for(int i = 1; i <= 100; i++)
		for(int j = i; j <= 100; j++){
			for(int op = 0; op < 2; op++){	
				int c = get(i, j, op);
//				cout << i << ' ' << j << ' ' << op << ' ' << c << endl;
				for(int x = c; x <= k; x++){
					if(f[j - i][op ^ 1][x - c][0]){
						f[j][op][x][0] = 1;
						to[j][op][x][0] = {j - i, op ^ 1, x - c, 0}; 
					}
					if(f[j - i][op ^ 1][x - c][1]){
						f[j][op][x][1] = 1;
						to[j][op][x][1] = {j - i, op ^ 1, x - c, 1}; 
					}
					if(op && i >= n){
						if(f[j - i][op ^ 1][x - c][0]){
							f[j][op][x][1] = 1;
							to[j][op][x][1] = {j - i, op ^ 1, x - c, 0}; 
						}
					}
				}
			}
		}
	for(int j = 1; j <= 100; j++)
		for(int op = 0; op < 2; op++)
			if(f[j][op][k][1]){
				ans = "";
				cdfs({j, op, k, 1});
				cout << ans << endl;
				return ;
			}
	puts("Impossible");	
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	while(t--) slv();
	return 0;
}
