#include <cstdio>
#include <vector>
#include <array>
#define min(A, B) (A < B ? A : B)
#define max(A, B) (A < B ? B : A)
typedef long long intt;

const int MX = 5010, P = 998244353;

std::vector <int> T[MX];

namespace solve
{
inline void add(int& x, int y)
{
	(x += y) >= P and (x -= P);
}

inline void add(int& x, intt y)
{
	x = (x + y) % P;
}

int qpow(int a, int p)
{
	int ret = 1;
	while (p)
	{
		if (p & 1)
			ret = (intt)ret * a % P;
		a = (intt)a * a % P;
		p >>= 1;
	}
	return ret;
}

namespace pc
{
int inv[MX];

void init(int n)
{
	inv[1] = 1;
	for (int i = 2; i <= n; inv[i] = (intt)(P - P / i) * inv[P % i] % P, i++);
}
}

namespace DP
{
struct poly
{
	std::vector <int> f;
	int d, k;

	poly(): f(MX), d(), k() {}
	poly(int d, int k): f(MX), d(d), k(k) {}

	void lsh(int x)
	{
		k += x;
	}

	poly vartheta() const
	{
		poly ret(d, k);
		for (int i = 0; i <= d; i++)
			ret.f[i] = (intt)f[i] * (k + i) % P;
		return ret;
	}

	int f1() const
	{
		int ret = 0;
		for (int i = 0; i <= d; i++)
			add(ret, f[i]);
		return ret;
	}

	poly operator+ (const poly& oth) const
	{
		poly ret;
		for (int i = 0; i <= d; i++)
			add(ret.f[k + i], f[i]);
		for (int i = 0; i <= oth.d; i++)
			add(ret.f[oth.k + i], oth.f[i]);
		for (int i = 0; i <= max(k + d, oth.k + oth.d); i++)
			if (ret.f[i])
			{
				for (int j = i; j <= max(k + d, oth.k + oth.d); j++)
					std::swap(ret.f[j - i], ret.f[j]);
				ret.d = max(k + d, oth.k + oth.d) - i;
				ret.k = i;
				break;
			}
		return ret;
	}

	void operator+= (const poly& oth)
	{
		*this = *this + oth;
	}

	poly operator* (const poly& oth) const
	{
		poly ret(d + oth.d, k + oth.k);
		for (int i = 0; i <= d; i++)
			for (int j = 0; j <= oth.d; j++)
				add(ret.f[i + j], (intt)f[i] * oth.f[j]);
		return ret;
	}

	void operator*= (const poly& oth)
	{
		*this = *this * oth;
	}

	poly operator/ (const poly& oth) const
	{
		poly ret(d - oth.d, k - oth.k), t = *this;
		int inv = qpow(oth.f[0], P - 2);
		for (int i = 0; i <= d - oth.d; i++)
		{
			ret.f[i] = (intt)t.f[i] * inv % P;
			for (int j = 0; j <= oth.d; j++)
				add(t.f[i + j], (intt)(P - ret.f[i]) * oth.f[j]);
		}
		return ret;
	}

	void operator/= (const poly& oth)
	{
		*this = *this / oth;
	}

	void upd(int mxd)
	{
		for (int i = 0; i <= mxd; i++)
			if (f[i])
			{
				for (int j = i; j <= mxd; j++)
					std::swap(f[j - i], f[j]);
				d = mxd - i;
				k = i;
				for (; not f[mxd]; mxd--);
				break;
			}
	}
} f[MX];

int prh[MX], siz[MX];

void init(int u)
{
	f[u] = poly();
	f[u].f[0] = 1;
}

void merge(int u, int v)
{
	f[u] *= f[v];
}

void split(int u, int v)
{
	f[u] /= f[v];
}

void DFS(int u, int fa = 0)
{
	init(u);
	siz[u] = 1;
	for (int v : T[u])
		if (v != fa)
			DFS(v, u),
			merge(u, v),
			siz[u] += siz[v];

	if (siz[u] > 1)
	{
		poly pr;
		for (int v : T[u])
			if (v != fa)
			{
				split(u, v);
				const poly& t = f[v].vartheta();
				prh[v] = 0;
				for (int i = 0; i <= t.d; i++)
					for (int j = 0; j <= f[u].d; j++)
						add(pr.f[t.k + i + 1], (intt)pc::inv[t.k + f[u].k + i + j] * t.f[i] % P * f[u].f[j]),
						add(prh[v], (intt)pc::inv[t.k + f[u].k + i + j] * t.f[i] % P * f[u].f[j]);
				merge(u, v);
			}
		pr.upd(siz[u]);
		f[u] = pr;
	}
	else
		f[u].lsh(1);
}

int DP(int n)
{
	DFS(1);
	int ret = 0;
	for (int i = 2; i <= n; i++)
		add(ret, (intt)(1 + P - prh[i]) * siz[i]);
	return ret;
}
}

int solve(int n)
{
	pc::init(n);
	return DP::DP(n);
}
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t, n;
	scanf("%*d%d", &t);
	while (t--)
	{
		scanf("%d", &n);
		for (int i = 1, u, v; i < n; i++)
			scanf("%d%d", &u, &v),
			T[u].push_back(v),
			T[v].push_back(u);
		printf("%d\n", solve::solve(n));
		for (int i = 1; i <= n; T[i++].clear());
	}
}