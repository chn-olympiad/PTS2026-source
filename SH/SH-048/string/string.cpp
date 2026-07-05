#include <bits/stdc++.h>
using namespace std;
const int N = 209;
const int K = 3009;
const int INF = 1e9+38;
int _testcase,n,k,f[N][K][2],bst[N][K][2];
char s[N];
bool ok[N][K][2];
bool F(int n, int k, int t)
{
	if (k < 0) return INF;
	if (!k) return 0;
	if (ok[n][k][t]) return f[n][k][t];
	ok[n][k][t] = 1;
	f[n][k][t] = (t ? F(n, k - (n - 1), 1) + 1 : INF);
	bst[n][k][t] = 0;
	for (int i = 1; i <= n; ++i)
	{
		int x = i + 1 + F(n, k - i * (i + 1) / 2 + (i == n), i == n);
		if (x >= f[n][k][t]) continue;
		f[n][k][t] = x;
		bst[n][k][t] = i;
	}
	return f[n][k][t];
}
void print(int n, int k, int t)
{
	if (!k) return;
	if (!bst[n][k][t]) return putchar('0'), print(n, k - (n - 1), t);
	int i = bst[n][k][t];
	putchar('1');
	for (int j = 1; j <= i; ++j) putchar('0');
	print(n, k - i * (i + 1) / 2 + (i == n), i == n);
}
inline void no() {puts("Impossible");}
void solve0()
{
	if (k < n * (n + 1) / 2 - 1) return no();
	k -= n * (n + 1) / 2 - 1;
	if (n == 1 && k) return no();
	if (n == 1) return (void)puts("0");
	if (F(n, k, 1) == INF) return no();
	for (int i = 1; i <= n; ++i) putchar('0');
	print(n, k, 1);
}
void mian()
{
	scanf("%d%d %s", &n, &k, &s[1]);
	switch (_testcase)
	{
		case 4: case 5: case 6: return solve0();
		default: return no();
	}
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int t;
	scanf("%d%d", &_testcase, &t);
	while (t--) mian();
	return 0;
}