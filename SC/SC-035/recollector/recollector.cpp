#include <cstdio>
#include <vector>
#include <algorithm>
#include <unordered_map>
namespace FastIn 
{
	const int S = 4e6 + 7;
	char *p1, *p2, buf[S];
	#define gc() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, S, stdin), p1 == p2) ? EOF : *p1++)
	inline void read(int &x)
	{
		x = 0;
		char c = gc();
		while (c < '0' || c > '9')
			c = gc();
		for (; c >= '0' && c <= '9'; c = gc())
			x = (x << 3) + (x << 1) + (c & 15);
	}
	#undef gc
}
using FastIn::read;
const int mod = 998244353;
inline int qpow(int a, int b)
{
	int res = 1;
	for (; b; a = (long long)(a) * a % mod, b >>= 1)
		(b & 1) && (res = (long long)(res) * a % mod);
	return res;
}
struct Edge { int v, nxt; } e[10007];
int sid, T, n, ans, idx = 1, h[5007], inv[5007], siz[5007];
inline void add(const int &u, const int &v) { e[++idx] = {v, h[u]}, h[u] = idx; }
std::vector<int> s, se, stk;
std::unordered_map<int, int> f[5007];
inline void DFS_calc(const int &u, const int &vi, const int &p)
{
	if (vi >= (int)(s.size()))
	{
		int slen = 0;
		for (const int &len : stk)
			slen += len;
		for (int i = 0, len; i < (int)(s.size()); ++i)
			len = stk[i],
			f[u][len + 1] = (f[u][len + 1] + (long long)(p) * len % mod * inv[slen]) % mod,
			se[i] = (se[i] + (long long)(p) * len % mod * inv[slen]) % mod;
		return;
	}
	for (std::unordered_map<int, int>::iterator it = f[s[vi]].begin(); it != f[s[vi]].end(); ++it)
		stk.push_back(it->first), DFS_calc(u, vi + 1, (int)((long long)(p) * it->second % mod)), stk.pop_back();
}
void DFS(const int &u, const int &fa)
{
	bool isleaf = true; siz[u] = 1;
	for (int i = h[u], v = e[i].v; i; v = e[i = e[i].nxt].v)
		v != fa && (DFS(v, u), siz[u] += siz[v], isleaf = false);
	if (isleaf)
		return (void)(f[u][1] = 1);
	s.clear(), se.clear();
	for (int i = h[u], v = e[i].v; i; v = e[i = e[i].nxt].v)
		v != fa && (s.push_back(v), se.push_back(0), true);
	DFS_calc(u, 0, 1);
	for (int i = 0, v; i < (int)(s.size()); ++i)
		v = s[i], ans = (ans + (long long)(mod + 1 - se[i]) * siz[v]) % mod;
}
inline void solve()
{
	read(n), ans = 0, idx = 1;
	for (int i = 1; i <= n; ++i)
		h[i] = 0, f[i].clear();
	for (int i = 1, u, v; i < n; ++i)
		read(u), read(v), add(u, v), add(v, u);
	DFS(1, 0), printf("%d\n", ans);
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for (int i = 1; i < 5007; ++i)
		inv[i] = qpow(i, mod - 2);
	for (read(sid), read(T); T; --T)
		solve();
	fclose(stdin), fclose(stdout);
	return 0;
}