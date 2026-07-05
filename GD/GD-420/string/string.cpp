#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll read() {
	ll ret = 0 ,f = 1; char ch = getchar();
	while (ch < '0' || ch > '9' ) f = (ch == '-' ? -f : f) ,ch = getchar();
	while (ch >= '0' && ch <= '9') ret = ret * 10 + ch - '0' ,ch = getchar();
	return ret * f;
}

const int N = 2010;
const int inf = 1e9;

int n ,k ,c ,T;
char s[N] ,t[N] ,u[N];
int f[N]; char g[N][N];

bool check(char *t ,int len) {
	int cnt = 0;
	for (int l = 1;l <= len;l++)
		for (int r = l;r <= len;r++) {
			bool f = 0;
			for (int k = 1;k <= min(n ,r - l + 1);k++)
				if (t[l + k - 1] != s[k]) {
					f = 1;
					if (t[l + k - 1] < s[k]) cnt++;
					break;
				}
			cnt += (!f && r - l + 1 < n);
		}
	if (cnt == k) {
		for (int i = 1;i <= len;i++) putchar(t[i]);
		puts("");
		return 1;
	}
	return 0;
}
bool dfs(int x ,int len) {
	if (x > len) {
		bool res = 0;
		for (int i = 1;i <= len + 1;i++) {
			for (int j = 1;j < i;j++) u[j] = t[j];
			for (int j = len + n;j >= i + n;j--) u[j] = t[j - n];
			for (int j = i;j <= i + n - 1;j++) u[j] = s[j - i + 1];
			res |= check(u ,len + n);
			if (res) return 1;
		}
		return 0;
	}
	bool res = 0;
	t[x] = '0' ,res |= dfs(x + 1 ,len);
	if (res) return 1;
	t[x] = '1' ,res |= dfs(x + 1 ,len);
	return res;
}
void solve1() {
	n = read() ,k = read();
	scanf("%s",s + 1);
	
	bool ok = 0;
	for (int lim = 0;lim <= 15;lim++) {
		ok |= dfs(1 ,lim);
		if (ok) return ;
	}
	
	puts("Impossible"); 
}

void solve2() {
	n = read() ,k = read();
	scanf("%s",s + 1);
	
	k -= n * (n + 1) / 2 - 1; 
	if (k < 0) return puts("Impossible") ,void();
	
	f[1] = 2 ,g[1][1] = '1' ,g[1][2] = '0';
	for (int i = 2;i <= k;i++) {
		f[i] = inf;
		for (int j = 1 ,p;j * (j - 1) / 2 < i && j <= n;j++)
			if (f[p = i - j * (j - 1) / 2] + j < f[i]) {
				f[i] = f[p] + j;
				for (int l = 1;l <= f[p];l++) g[i][l] = g[p][l];
				g[i][f[p] + 1] = '1';
				for (int l = f[p] + 2;l <= f[i];l++) g[i][l] = '0';
			}
	}
	
	int rep = k / (n - 1) ,ans = inf ,pos = 0;
	for (int i = 1 ,val;i <= rep;i++)
		if ((val = i + f[k - (n - 1) * i]) < ans)
			ans = val ,pos = i;
	
	for (int i = 1;i <= n;i++) putchar(s[i]);
	for (int i = 1;i <= pos;i++) putchar('0');
	for (int i = 1;i <= f[k - (n - 1) * pos];i++) putchar(g[k - (n - 1) * pos][i]);
	puts("");
}

int main() {
	freopen("string.in" ,"r" ,stdin);
	freopen("string.out" ,"w" ,stdout);
	c = read() ,T = read();
	
	while (T--) {
//		solve2();
		if (c <= 3) solve1();
		else if (c <= 6) solve2();
		else solve1();
	}
	
	return 0;
}
//我去，拿到题没有一点思路，想了 1.5h 也没有收获，只能 30pts 跑路了 （目前还剩 2h） 
// c<=3 爆搜   c<=6 直接简单构造 
