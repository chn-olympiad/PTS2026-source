#include<bits/stdc++.h>
using namespace std;
#define int long long
inline int read(){
	int x = 0; bool f = 1; char c = getchar();
	for(; !isdigit(c); c = getchar()) if(c == '-') f = 0;
	for(; isdigit(c); c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return f ? x : -x;
}
const int N = 200 + 10;
int n, k;
char s[N], t[N];
bool vis[16][1 << 15];
int ans, p;
bool cmp(int l, int r){
	for(int i = 1, j = l; i <= n && j <= r; i++, j++){
		if(s[i] != t[j])	return s[i] > t[j];
	}
	return n > r - l + 1;
}
bool check(int len, int x){
	int cnt = 0;
	for(int i = len - 1; ~i; i--){
		if(x >> i & 1)	t[++cnt] = '1';
		else	t[++cnt] = '0';
	}
	int res = 0;
	for(int i = 1; i <= cnt; i++){
		for(int j = i; j <= cnt; j++){
			if(cmp(i, j))	res++;
		}
	}
	return res == k;
}
void dfs(int len, int res){
	if(len == 16)	return;
	if(vis[len][res])	return;
	vis[len][res] = 1;
	if(check(len, res)){
		if(len < ans)	ans = len, p = res;
		return;
	}
	dfs(len + 1, res | 1 << len);
	dfs(len + 1, res);
	dfs(len + 1, res << 1);
	dfs(len + 1, res << 1 | 1);
}
void work(){
	n = read(), k = read();
	scanf("%s", s + 1);
	int t = 0;
	for(int i = 1; i <= n; i++)	t = t << 1 | (s[i] - '0');
	ans = 1e18;
	for(int i = 1; i <= 15; i++){
		for(int s = 0; s < 1 << 15; s++)	vis[i][s] = 0;
	}
	dfs(n, t);
	if(ans == 1e18)	puts("Impossible");
	else{
		for(int i = ans - 1; ~i; i--)	cout << (p >> i & 1);
		cout << endl;
	}
}
signed main(){
	freopen("string.in", "r", stdin), freopen("string.out", "w", stdout);
	// freopen(".in", "r", stdin), freopen(".out", "w", stdout);
	int id = read();
	for(int t = read(); t; t--){
		work();
	}
	return 0;
}