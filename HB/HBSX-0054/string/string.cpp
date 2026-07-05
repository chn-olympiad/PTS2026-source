#include <cstdio>
#include <bitset>
#include <cassert>
#include <cstring>
#define min(A, B) (A < B ? A : B)
#define max(A, B) (A < B ? B : A)

const int MX = 210;

char s[MX];

namespace solve0
{
char ans[MX];

bool check(int n, int l, int k)
{
	for (int i = 1; i + n - 1 <= l; i++)
	{
		bool fl = true;
		for (int j = 1; j <= n; j++)
			if (ans[i + j - 1] != s[j])
			{
				fl = false;
				break;
			}
		if (fl)
		{
			int cnt = 0;
			for (int i = 1; i <= l; i++)
			{
				int j = 1;
				for (; i + j - 1 <= l; j++)
				{
					if (ans[i + j - 1] > s[j])
						break;
					if (ans[i + j - 1] < s[j])
					{
						cnt += l - (i + j - 1) + 1;
						break;
					}
					if (s[j + 1])
						cnt++;
				}
			}
			if (cnt == k)
				return true;
			return false;
		}
	}
	return false;
}

bool solve(int n, int k)
{
	for (int l = n; l <= 15; l++)
	{
		ans[l + 1] = 0;
		for (int s = 0; s < 1 << l; s++)
		{
			for (int i = 1; i <= l; i++)
				ans[i] = '0' + (s >> i - 1 & 1);
			if (check(n, l, k))
				return true;
		}
	}
	return false;
}
}

namespace solve1
{
const int MX = 2010;

char ans[MX];
int cnt[MX];

namespace DP
{
std::bitset <MX> f[MX][2];

bool DP(int n, int l, int k)
{
	f[0][0].set(0);
	for (int i = 1; i <= l + 1; i++)
	{
		f[i][0].reset();
		f[i][1].reset();
		for (int j = 0; j < i; j++)
			f[i][i - j - 1 >= n] |= f[j][0] << cnt[i - j - 1],
			f[i][1] |= f[j][1] << cnt[i - j - 1];
	}
	if (f[l + 1][1].test(k))
	{
		ans[l + 1] = 0;
		memset(ans + 1, '0', sizeof(char) * l);
		int i = l + 1, j = k, x = 1;
		for (; i; )
		{
			for (int z = i - 1; ~z; z--)
				if (f[z][x].test(j - cnt[i - z - 1]))
				{
					j -= cnt[i - z - 1];
					i = z;
					ans[i] = '1';
					break;
				}
				else if (x and i - z - 1 >= n and f[z][0].test(j - cnt[i - z - 1]))
				{
					j -= cnt[i - z - 1];
					i = z;
					x = 0;
					ans[i] = '1';
					break;
				}
		}
		return true;
	}
	else
		return false;
}
}

bool solve(int n, int k)
{
	if (n == 1)
		return false;

	for (int l = 0; ; l++)
	{
		int sum = 0;
		for (int i = 1; i <= l; i++)
			sum += min(n - 1, l - i + 1);
		cnt[l] = sum;
		if (l == n and cnt[n] > k)
			return false;
		if (l >= n and sum >= k and DP::DP(n, l, k))
			return true;
	}
	return false;
}
}

namespace solve2
{
const int MX = 2010;

char ans[MX];
int cnt[MX], c1[MX];

namespace DP
{
std::bitset <MX> f[MX][2][2];

inline int f0(int l, int n, int i, int j)
{
	// int ret = 0;
	// for (int z = i; z < j; z++)
	// 	ret += l - z + 1;
	// assert(ret == (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1);
	// return ret;
	return (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1;
}

inline int f1(int l, int n, int i, int j)
{
	// int ret = 0;
	// for (int z = i; z < j; z++)
	// 	ret += z + n - 1 >= j ? l - z + 1 : n - 1;
	// assert(ret == max(j - i - n + 1, 0) * (n - 1) + ((l - max(j - n + 1, i) + 1 + (l - j + 2)) * (j - 1 - max(j - n + 1, i) + 1) >> 1));
	// return ret;
	return max(j - i - n + 1, 0) * (n - 1) + ((l - max(j - n + 1, i) + 1 + (l - j + 2)) * (j - 1 - max(j - n + 1, i) + 1) >> 1);
}

bool DP(int n, int l, int k)
{
	f[l + 1][0][0].reset();
	f[l + 1][0][1].reset();
	f[l + 1][1][0].reset();
	f[l + 1][1][1].reset();
	f[l + 1][0][0].set(0);
	f[l + 1][1][0].set(0);
	for (int i = l; ~i; i--)
	{
		f[i][0][0].reset();
		f[i][0][1].reset();
		f[i][1][0].reset();
		f[i][1][1].reset();
		for (int j = i + 1; j <= l + 1; j++)
			// if (j <= l)
			{
				f[i][0][0] |= f[j][1][0] << f0(l, n, i, j);
				f[i][0][1] |= f[j][1][1] << f0(l, n, i, j);
				f[i][1][j - i >= n] |= f[j][0][0] << f1(l, n, i, j);
				f[i][1][1] |= f[j][0][1] << f1(l, n, i, j);
			}
			// else
			// {
			// 	if ((l - i + 2) * (l - i + 1) >> 1 < MX)
			// 		f[i][0][0].set((l - i + 2) * (l - i + 1) >> 1);
			// 	if (max(l + 1 - i - n + 1, 0) * (n - 1) + ((l - (l + 1 - n + 1) + (l - (l + 1) + 2)) * (n - 1) >> 1) < MX)
			// 		f[i][1][l - i + 1 >= n].set(max(l + 1 - i - n + 1, 0) * (n - 1) + ((l - (l + 1 - n + 1) + (l - (l + 1) + 2)) * (n - 1) >> 1));
			// }
	}
	if (f[1][0][1].test(k) or f[1][1][1].test(k))
	{
		ans[l + 1] = 0;
		int i = 1, j = k, x = 1, c = f[1][1][1].test(k);
		for (; i <= l; )
		{
			for (int z = i + 1; ; z++)
				if (j >= (c ? f1(l, n, i, z) : f0(l, n, i, z)) and f[z][not c][x].test(j - (c ? f1(l, n, i, z) : f0(l, n, i, z))))
				{
					j -= (c ? f1(l, n, i, z) : f0(l, n, i, z));
					memset(ans + i, '0' + c, sizeof(char) * (z - i));
					i = z;
					c = not c;
					break;
				}
				else if (j >= (c ? f1(l, n, i, z) : f0(l, n, i, z)) and x and c and z - i >= n and f[z][not c][0].test(j - (c ? f1(l, n, i, z) : f0(l, n, i, z))))
				{
					j -= (c ? f1(l, n, i, z) : f0(l, n, i, z));
					memset(ans + i, '0' + c, sizeof(char) * (z - i));
					i = z;
					c = not c;
					x = 0;
					break;
				}
		}
		return true;
	}
	else
		return false;
}
}

bool solve(int n, int k)
{
	if (DP::f1(n, n, 1, n + 1) > k)
		return false;
	for (int l = n; DP::f1(l, n, 1, l + 1) <= k; l++)
		if (l * (l + 1) >> 1 >= k and DP::DP(n, l, k))
			return true;
	return false;
}
}

namespace solve3
{
const int MX = 2010;

char ans[MX];
int cnt[MX], c1[MX];

namespace DP
{
std::bitset <MX> f[MX][3][2];

inline int f0_less(int l, int n, int p, int i, int j)
{
	int ret = 0;
	for (int z = i; z < j; z++)
		ret += (z + p < j ? l - z + 1 : z + p == j ? l - z + 1 : j - z);
	// assert(ret == (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1);
	return ret;
	// return (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1;
}

inline int f0_ge(int l, int n, int p, int i, int j)
{
	int ret = 0;
	for (int z = i; z < j; z++)
		ret += (z + p < j ? l - z + 1 : z + p == j ? min(l, z + n - 2) - z + 1 : j - z);
	// assert(ret == (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1);
	return ret;
	// return (l - i + 1 + l - (j - 1) + 1) * (j - i) >> 1;
}

inline int f1(int l, int n, int p, int i, int j)
{
	// int ret = 0;
	// for (int z = i; z < j; z++)
	// 	ret += z + n - 1 >= j ? l - z + 1 : n - 1;
	// assert(ret == max(j - i - n + 1, 0) * (n - 1) + ((l - max(j - n + 1, i) + 1 + (l - j + 2)) * (j - 1 - max(j - n + 1, i) + 1) >> 1));
	// return ret;
	return 0;
}

bool DP(int n, int l, int k, int p)
{
	f[l + 1][0][0].reset();
	f[l + 1][0][1].reset();
	f[l + 1][1][0].reset();
	f[l + 1][1][1].reset();
	f[l + 1][2][0].reset();
	f[l + 1][2][1].reset();
	f[l + 1][0][0].set(0);
	f[l + 1][1][0].set(0);
	f[l + 1][2][0].set(0);
	for (int i = l; ~i; i--)
	{
		f[i][0][0].reset();
		f[i][0][1].reset();
		f[i][1][0].reset();
		f[i][1][1].reset();
		f[i][2][0].reset();
		f[i][2][1].reset();
		for (int j = i + 1; j <= l + 1; j++)
			// if (j <= l)
			{
				f[i][0][0] |= f[j][1][0] << f0_less(l, n, p, i, j) | f[j][2][0] << f0_ge(l, n, p, i, j);
				f[i][0][1] |= f[j][1][1] << f0_less(l, n, p, i, j) | f[j][2][1] << f0_ge(l, n, p, i, j);;
				if (j - i >= n)
					f[i][0][1] |= (f[j][0][0] | f[j][0][1] | f[j][1][0] | f[j][1][1] | f[j][2][0] | f[j][2][1]) << f0_ge(l, n, p, i, j - (n - p));
				if (j - i < n - p)
					f[i][1][0] |= f[j][0][0] << f1(l, n, p, i, j),
					f[i][1][1] |= f[j][0][1] << f1(l, n, p, i, j);
				else
					f[i][2][0] |= f[j][0][0] << f1(l, n, p, i, j),
					f[i][2][1] |= f[j][0][1] << f1(l, n, p, i, j);
			}
			// else
			// {
			// 	if ((l - i + 2) * (l - i + 1) >> 1 < MX)
			// 		f[i][0][0].set((l - i + 2) * (l - i + 1) >> 1);
			// 	if (max(l + 1 - i - n + 1, 0) * (n - 1) + ((l - (l + 1 - n + 1) + (l - (l + 1) + 2)) * (n - 1) >> 1) < MX)
			// 		f[i][1][l - i + 1 >= n].set(max(l + 1 - i - n + 1, 0) * (n - 1) + ((l - (l + 1 - n + 1) + (l - (l + 1) + 2)) * (n - 1) >> 1));
			// }
	}
	if (f[1][0][1].test(k) or f[1][1][1].test(k) or f[1][2][1].test(k))
	{
		ans[l + 1] = 0;
		int i = 1, j = k, x = 1, c = f[1][1][1].test(k) ? 1 : f[1][2][1].test(k) << 1;
		for (; i <= l; )
		{
			for (int z = i + 1; ; z++)
				if (j >= (c ? f1(l, n, p, i, z) : f0_less(l, n, p, i, z)) and f[z][not c][x].test(j - (c ? f1(l, n, p, i, z) : f0_less(l, n, p, i, z))))
				{
					j -= (c ? f1(l, n, p, i, z) : f0_less(l, n, p, i, z));
					memset(ans + i, '0' + (bool)c, sizeof(char) * (z - i));
					i = z;
					c = not c;
					break;
				}
				else if (j >= (c ? f1(l, n, p, i, z) : f0_ge(l, n, p, i, z)) and not c and f[z][2][x].test(j - (c ? f1(l, n, p, i, z) : f0_ge(l, n, p, i, z))))
				{
					j -= (c ? f1(l, n, p, i, z) : f0_ge(l, n, p, i, z));
					memset(ans + i, '0' + (bool)c, sizeof(char) * (z - i));
					i = z;
					c = 2;
					break;
				}
				else if (z - i >= n and x and not c and j >= f0_ge(l, n, p, i, z - (n - p)) and f[z][0][0].test(j - f0_ge(l, n, p, i, z - (n - p))))
				{
					j -= f0_ge(l, n, p, i, z - (n - p));
					memset(ans + i, '0', sizeof(char) * (z - i));
					memset(ans + z - (n - p), '1', sizeof(char) * (n - p));
					i = z;
					c = 0;
					x = 0;
					break;
				}
				else if (z - i >= n and x and not c and j >= f0_ge(l, n, p, i, z - (n - p)) and f[z][1][0].test(j - f0_ge(l, n, p, i, z - (n - p))))
				{
					j -= f0_ge(l, n, p, i, z - (n - p));
					memset(ans + i, '0', sizeof(char) * (z - i));
					memset(ans + z - (n - p), '1', sizeof(char) * (n - p));
					i = z;
					c = 1;
					x = 0;
					break;
				}
				else if (z - i >= n and x and not c and j >= f0_ge(l, n, p, i, z - (n - p)) and f[z][2][0].test(j - f0_ge(l, n, p, i, z - (n - p))))
				{
					j -= f0_ge(l, n, p, i, z - (n - p));
					memset(ans + i, '0', sizeof(char) * (z - i));
					memset(ans + z - (n - p), '1', sizeof(char) * (n - p));
					i = z;
					c = 2;
					x = 0;
					break;
				}
		}
		return true;
	}
	else
		return false;
}
}

bool solve(int n, int k)
{
	int p;
	for (int i = 1; i <= n; i++)
		if (s[i] == '0')
			p = i;
	if (p == n)
	{
		if (solve1::solve(n, k))
			return memcpy(ans, solve1::ans, sizeof(solve1::ans)), true;
		return false;
	}
	if (DP::f0_ge(n, n, p, 1, p + 1) > k)
		return false;
	for (int l = n; DP::f1(l, n, p, 1, l + 1) <= k; l++)
		if (l * (l + 1) >> 1 >= k and DP::DP(n, l, k, p))
			return true;
	return false;
}
}

int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	int c, t, n, k;
	scanf("%d%d", &c, &t);
	while (t--)
	{
		scanf("%d%d%s", &n, &k, s + 1);
		if (c <= 3)
			printf("%s\n", solve0::solve(n, k) ? solve0::ans + 1 : "Impossible");
		else if (c <= 6)
			printf("%s\n", solve1::solve(n, k) ? solve1::ans + 1 : "Impossible");
		else if (c <= 9)
			printf("%s\n", solve2::solve(n, k) ? solve2::ans + 1 : "Impossible");
		else if (c <= 12)
			printf("%s\n", solve3::solve(n, k) ? solve3::ans + 1 : "Impossible");
	}
}