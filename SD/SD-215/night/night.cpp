#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
int op, T;
int n, m;
int a[252], b[252], c[252], f[1002], l, r, cnt;
bool ans;
inline void dfs(int x)
{
	if(ans) return;
	if(m + x == n)
	{
		for(int i = l;i <= r;++ i) if(f[i] != b[i - l + 1]) return;
		puts("Yes");
		for(int i = 1;i <= x;++ i) cout << c[i] << ' ';
		putchar(10);
		ans = 1;
		return;
	}
	int A = f[l], B = f[l + 1];
	c[++ x] = 1;
	f[++ r] = A ^ B;
	l += 2;
	dfs(x);
	-- r;
	l -= 2;
	f[l] = A, f[l + 1] = B;
	c[x] = 2;
	A = f[r - 1], B = f[r];
	f[-- l] = A ^ B;
	r -= 2;
	dfs(x);
	++ l;
	r += 2;
	f[r - 1] = A, f[r] = B;
}
inline void solve1()
{
	l = 251, r = 250 + n;
	for(int i = 1;i <= n;++ i) f[i + 250] = a[i];
	ans = 0;
	dfs(0);
	if(!ans) puts("No");
}
inline void solve()
{
	n = read(), m = read();
	for(int i = 1;i <= n;++ i) a[i] = read();
	for(int i = 1;i <= m;++ i) b[i] = read();
	if(op <= 2) return (void)solve1();
	else if(op == 3 || m == 1)
	{
		for(int i = 2;i <= n;++ i) a[i] ^= a[i - 1];
		if(a[n] == b[1])
		{
			puts("Yes");
			for(int i = 1;i <= n - 1;++ i) cout << "1 ";
			putchar(10);
		}
		else puts("No");
		return;
	}
	else if(op <= 6)
	{
		a[0] = 0;
		for(int i = 1;i <= n;++ i) a[0] ^= a[i];
		if(a[0] != (b[1] ^ b[2])) return (void)puts("No");
		for(int i = 1;i <= n;++ i)
		{
			cnt = 0;
			for(int j = i;j <= n;++ j)
			{
				cnt ^= a[j];
				if(cnt == b[1] || cnt == b[2])
				{
					puts("Yes");
					for(int k = 1;k <= n - 2;++ k) cout << rand() % 2 + 1 << ' ';
					putchar(10);
					return;
				}
			}
		}
		puts("No");
		return;
	}
	puts("No");
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	srand((unsigned)time(0));
	op = read(), T = read();
	while(T --) solve();
	return 0;
}
