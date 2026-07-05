#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
#include <cstdint>
#include <vector> 

using namespace std;

constexpr int MN = 8192 + 16;
int h[MN], nx[MN << 1], to[MN << 1], cnt;

void jb(int f, int t) // jia bian
{
	nx[++cnt] = h[f];
	to[cnt] = t;
	h[f] = cnt;
}

int n;

using u32 = uint32_t;
using u64 = uint64_t;

constexpr u32 mod = 998244353;

u32 f[MN][MN];

u32 tmp[MN];

void juanji(const u32 *a, const u32 *b, u32 *c, int sa, int sb)
{
	for(int i = 0; i < sa; i++)
	{
		for(int j = 0; j < sb; j++)
		{
			c[i+j] += a[i] * (u64)b[j] % mod;
			if(c[i+j] >= mod) c[i+j] -= mod;
		}
	}
}

u32 tm[MN];

int siz[MN];

u32 _len = 1;

u32 fp(u64 a, u64 b)
{
	u64 res = 1;
	while(b)
	{
		if(b & 1) (res *= a) %= mod;
		(a *= a) %= mod;
		b >>= 1;
	}
	return res;
}

u32 inv[MN << 1];

u32 ans = 0;

void dfs(int p, int fa)
{
	siz[p] = 1;
	memset(f[p], 0, (n + 10) << 2);
	vector<int> vec;
	for(int i = h[p]; i; i = nx[i])
	{
		int v = to[i];
		if(v == fa) continue;
		vec.push_back(v);
		dfs(v, p);
		siz[p] += siz[v];
	}
	if(siz[p] == 1)
	{
		f[p][1] = 1;
		return ;
	}
	if(vec.size() == 1)
	{
		int v = vec[0];
		for(int i = 2; i <= siz[p]; i++)
		{
			f[p][i] = f[v][i - 1];
		}
		return ;
	}
	for(int v1 : vec)
	{
		memset(tmp, 0, (n + 10) << 2);
		tmp[0] = 1;
		int s0 = 1;
		for(int v2 : vec)
		{
			if(v1 == v2) continue;
			memset(tm, 0, (s0 + siz[v2] + 1) << 2);
			juanji(tmp, f[v2], tm, s0, siz[v2] + 1);
			s0 = s0 + siz[v2] + 1;
			memcpy(tmp, tm, s0 << 2);
		}
		u32 ans0 = 0;
		for(int i = 0; i < s0; i++)
		{
			if(tmp[i])for(int j = 1; j <= siz[v1]; j++)
			{
				u32 v0 = tmp[i] * (u64)f[v1][j] % mod * (u64)j % mod;
				v0 = v0 * (u64)inv[i + j] % mod; 
//				cerr << "aaa";
				f[p][1+j] += v0;
				if(f[p][1+j] >= mod) f[p][1+j] -= mod;
				ans0 += v0;
				if(ans0 >= mod) ans0 -= mod;
			}
		}
		ans0 = 1 + mod - ans0;
		if(ans0 >= mod) ans0 -= mod;
		ans = ((u64)ans + ans0 * (u64)siz[v1]) % mod;
	}
}


void main1()
{
	cin >> n;
	memset(h, 0, (n+10) << 2);
	cnt = 0;
	ans = 0;
	_len = 1;
	while(_len <= (u32)n) _len <<= 1;
	for(int i = 1; i < n; i++)
	{
		int a, b;
		cin >> a >> b;
		jb(a, b);
		jb(b, a);
	}
	dfs(1, 0);
	cout << ans << '\n';
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	inv[1] = 1;
	for(int i = 2; i < (MN << 1); i++) inv[i] = mod - inv[mod % i] * (u64)(mod / i) % mod;
	int C, T;
	cin >> C >> T;
	while(T--) main1();
	return 0;
}




