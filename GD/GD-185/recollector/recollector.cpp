#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
using namespace std;
const int N = 5e3 + 5, P = 998244353;
int c, t, n, ans;

void read(int &x)
{
	x = 0;char c = getchar();
	while(c < 48 || 57 < c)c = getchar();
	while(48 <= c && c <= 57)x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
}

int qpow(int a, int b)
{
	int res = 1;
	while(b)
	{
		if(b & 1)res = 1ll * res * a % P;
		a = 1ll * a * a % P;
		b >>= 1;
	}
	return res;
}

int fac[N], inv[N];
void init(int n)
{
	fac[0] = inv[0] = 1;
	for(int i = 1;i <= n;i++)fac[i] = 1ll * fac[i - 1] * i % P;
	inv[n] = qpow(fac[n], P - 2);for(int i = n - 1;i >= 1;i--)inv[i] = 1ll * inv[i + 1] * (i + 1) % P;
	for(int i = 1;i <= n;i++)inv[i] = 1ll * inv[i] * fac[i - 1] % P;
}

int idx, h[N];
struct edge{int to, nxt;}e[N << 1];
void addEdge(int u, int v)
{
	e[++idx] = (edge){v, h[u]};
	h[u] = idx;
}

int a[N], sz[N], mxl[N];
int tmp[N], len[N][N], pre[N][N], suf[N][N];
void DFS(int u, int f)
{
	vector <int> vec;
	sz[u] = mxl[u] = 1;
	for(int i = h[u];i;i = e[i].nxt)
	{
		int v = e[i].to;
		if(v == f)continue;
		DFS(v, u), sz[u] += sz[v], mxl[u] = max(mxl[u], mxl[v] + 1), vec.push_back(v);
	}
	if(vec.empty())return void(len[u][1] = 1);
	if(vec.size() == 1)
	{
		int v = vec.front();
		for(int i = 1;i <= mxl[v];i++)len[u][i + 1] = len[v][i];
		return void(a[v] = 1);
	}

	int mx1 = mxl[vec.front()];
	for(int i = 1;i <= mx1;i++)pre[0][i] = len[vec.front()][i];
	for(int i = 1;i < vec.size();i++)
	{
		int v = vec[i];pre[i][1] = 0;
		for(int j = 1;j <= mx1;j++)
			for(int k = 1;k <= mxl[v];k++)
				pre[i][j + k] = 0;
		for(int j = 1;j <= mx1;j++)
			for(int k = 1;k <= mxl[v];k++)
				pre[i][j + k] = (pre[i][j + k] + 1ll * pre[i - 1][j] * len[v][k] % P) % P;
		mx1 += mxl[v];
	}

	int mx2 = mxl[vec.back()];
	for(int i = 1;i <= mx2;i++)suf[vec.size() - 1][i] = len[vec.back()][i];
	for(int i = vec.size() - 2;i >= 0;i--)
	{
		int v = vec[i];suf[i][1] = 0;
		for(int j = 1;j <= mx2;j++)
			for(int k = 1;k <= mxl[v];k++)
				suf[i][j + k] = 0;
		for(int j = 1;j <= mx2;j++)
			for(int k = 1;k <= mxl[v];k++)
				suf[i][j + k] = (suf[i][j + k] + 1ll * suf[i + 1][j] * len[v][k] % P) % P;
		mx2 += mxl[v];
	}

	mx1 = 0, mx2 -= mxl[vec.front()];
	for(int i = 1;i <= mx2;i++)
		for(int j = 1;j <= mxl[vec.front()];j++)
		{
			a[vec.front()] = (a[vec.front()] + 1ll * len[vec.front()][j] * suf[1][i] % P * j % P * inv[i + j] % P) % P;
			len[u][j + 1] = (len[u][j + 1] + 1ll * len[vec.front()][j] * suf[1][i] % P * j % P * inv[i + j] % P) % P;
		}
	for(int i = 1;i < vec.size() - 1;i++)
	{
		int v = vec[i];
		mx1 += mxl[vec[i - 1]], mx2 -= mxl[vec[i]];
		for(int j = 1;j <= mx1 + mx2;j++)tmp[j] = 0;
		for(int j = 1;j <= mx1;j++)
			for(int k = 1;k <= mx2;k++)
				tmp[j + k] = (tmp[j + k] + 1ll * pre[i - 1][j] * suf[i + 1][k] % P) % P;
		for(int j = 1;j <= mx1 + mx2;j++)
			for(int k = 1;k <= mxl[v];k++)
			{
				a[v] = (a[v] + 1ll * len[v][k] * tmp[j] % P * k % P * inv[j + k] % P) % P;
				len[u][k + 1] = (len[u][k + 1] + 1ll * len[v][k] * tmp[j] % P * k % P * inv[j + k] % P) % P;
			}
	}
	mx1 += mxl[vec[vec.size() - 2]], mx2 = 0;
	for(int i = 1;i <= mx1;i++)
		for(int j = 1;j <= mxl[vec.back()];j++)
		{
			a[vec.back()] = (a[vec.back()] + 1ll * len[vec.back()][j] * pre[vec.size() - 2][i] % P * j % P * inv[i + j] % P) % P;
			len[u][j + 1] = (len[u][j + 1] + 1ll * len[vec.back()][j] * pre[vec.size() - 2][i] % P * j % P * inv[i + j] % P) % P;
		}
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);

	init(5e3), read(c), read(t);
	while(t--)
	{
		ans = 0;
		idx = 0, memset(h, 0, sizeof(h));
		memset(mxl, 0, sizeof(mxl));
		memset(a, 0, sizeof(a)), memset(len, 0, sizeof(len));

		read(n);
		for(int i = 1, u, v;i < n;i++)read(u), read(v), addEdge(u, v), addEdge(v, u);
		DFS(1, 0);for(int i = 2;i <= n;i++)ans = (ans + 1ll * sz[i] * ((1 - a[i] + P) % P) % P) % P;
		printf("%d\n", ans);
	}
	return 0;
}
