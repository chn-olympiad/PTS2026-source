#include <queue>
#include <cstdio>
#include <random>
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
	inline void readstr(char *s)
	{
		char c = gc(); int l = 0;
		while (c != '0' && c != '1')
			c = gc();
		for (; c == '0' || c == '1'; c = gc())
			s[++l] = c;
	}
	#undef gc
}
using FastIn::read;
using FastIn::readstr;
int sid, T, n, m;
char s[207];
// namespace task0
// {
// 	std::deque<char> q;
// 	std::vector<int> ans;
// 	inline bool cmp(const int &l, const int &r)
// 	{
// 		for (int i = l; i <= r && i - l + 1 <= n; ++i)
// 			if (q[i] < s[i - l + 1])
// 				return true;
// 			else if (q[i] > s[i - l + 1])
// 				return false;
// 		return r - l + 1 < n;
// 	}
// 	inline int addhead(const int &val, int rem)
// 	{
// 		q.push_front(val);
// 		for (int i = 0; i < (int)(q.size()); ++i)
// 			if (q[i] < s[i])
// 				return rem -= q.size() - i;
// 			else if (q[i] == s[i])
// 			{
// 				if (--rem < 0)
// 					return rem;
// 			}
// 			else
// 				return rem;
// 		return rem;
// 	}
// 	inline int addtail(const int &val, int rem)
// 	{
// 		q.push_back(val);
// 		for (int i = 0; i < (int)(q.size()); ++i)
// 			if (cmp(l, r) && --rem < 0)
// 				return rem;
// 		return rem;
// 	}
// 	inline void solve()
// 	{
// 		while (q.size())
// 			q.pop_back();
// 		for (int i = n; i; --i)
// 			if ((tm = addhead(s[i], m)) < 0)
// 				return (void)(printf("Impossible\n"));
// 			else
// 				m = tm;
		
// 	}
// }
namespace task1
{
	inline bool solve(const int &len)
	{
		int St = 0, ans;
		for (int i = 1; i <= n; ++i)
			St |= ((s[i] & 1) << (i - 1));
		for (int st = 0; st < (1 << len); ++st)
		{
			bool gp = false; ans = 0;
			for (int i = 0; i < len && !gp; ++i)
				if (((st >> i) & ((1 << n) - 1)) == St)
					gp = true;
			if (!gp)
				continue;
			for (int l = 0; l < len; ++l)
				for (int r = l; r < len; ++r)
				{
					int isans = 0;
					for (int i = l; i <= r; ++i)
						if (((st >> i) & 1) < (s[i - l + 1] & 1))
						{
							isans = 1;
							break;
						}
						else if (((st >> i) & 1) > (s[i - l + 1] & 1))
						{
							isans = 2;
							break;
						}
					if (!isans)
						isans = r - l + 1 < n ? 1 : 2;
					if (isans == 1)
						++ans;
				}
			if (ans == m)
			{
				for (int i = 0; i < len; ++i)
					putchar(((st >> i) & 1) | '0');
				putchar('\n');
				return true;
			}
		}
		return false;
	}
	inline void solve()
	{
		for (int i = n; i < 15; ++i)
			if (solve(i))
				return;
	}
}
namespace task2
{
	std::vector<std::vector<std::vector<int>>> F;
	inline int& f(const int &i, const int &j, const int &k)
	{
		if ((int)(F.size()) <= i)
			F.resize(i + 1);
		if ((int)(F[i].size()) <= j)
			F[i].resize(j + 1);
		if ((int)(F[i][j].size()) <= k)
			F[i][j].resize(k + 1);
		return F[i][j][k];
	}
	struct State { int i, j, k; };
	std::queue<State> q;
	inline bool chkspecial()
	{
		for (int i = 1; i <= n; ++i)
			if (s[i] == '1')
				return false;
		return true;
	}
	#define val(len) ((len) < n ? ((len) * ((len) + 1) >> 1) : ((((len) << 1) - n + 2) * (n - 1) >> 1))
	inline void solve()
	{
		if (n == 1 || m < val(n))
			return (void)(printf("Impossible\n"));
		while (q.size())
			q.pop();
		f(0, 0, 0) = -1, q.push({0, 0, 0});
		while (q.size())
		{
			int i = q.front().i, j = q.front().j, k = q.front().k; q.pop();
			if (j == m)
			{
				while (j)
				{
					int tmp = f(i, j, k);
					putchar(k ? '0' : '1'),
					--i, j -= k ? val(k) - val(k - 1) : 0, k = tmp;
				}
				break;
			}
			if (j > m)
				continue;
			k && !f(i + 1, j, 0) && (f(i + 1, j, 0) = k, q.push({i + 1, j, 0}), true),
			!f(i + 1, j + val(k + 1) - val(k), k + 1) && (f(i + 1, j + val(k + 1) - val(k), k + 1) = k, q.push({i + 1, j + val(k + 1) - val(k), k + 1}), true);
		}
		putchar('\n'), F.clear();
	}
	#undef f
	#undef val
}
namespace task3
{
	std::vector<std::vector<std::vector<int>>> F;
	inline int& f(const int &i, const int &j, const int &k)
	{
		if ((int)(F.size()) <= i)
			F.resize(i + 1);
		if ((int)(F[i].size()) <= j)
			F[i].resize(j + 1);
		if ((int)(F[i][j].size()) <= k)
			F[i][j].resize(k + 1);
		return F[i][j][k];
	}
	struct State { int i, j, k; };
	std::queue<State> q;
	inline bool chkspecial()
	{
		for (int i = 1; i <= n; ++i)
			if (s[i] == '0')
				return false;
		return true;
	}
	#define val(len) ((len) < n ? 0 : (((len) - n + 1) * ((len) - n + 2) >> 1))
	inline void solve()
	{
		if (m < val(n))
			return (void)(printf("Impossible\n"));
		while (q.size())
			q.pop();
		f(0, 0, 0) = -1, q.push({0, 0, 0});
		while (q.size())
		{
			int i = q.front().i, j = q.front().j, k = q.front().k; q.pop();
			if ((i * (i + 1) >> 1) - j == m)
			{
				while (i)
				{
					int tmp = f(i, j, k);
					putchar(k ? '1' : '0'),
					--i, j -= k ? val(k) - val(k - 1) : 0, k = tmp;
				}
				break;
			}
			!f(i + 1, j, 0) && (f(i + 1, j, 0) = k, q.push({i + 1, j, 0}), true),
			!f(i + 1, j + val(k + 1) - val(k), k + 1) && (f(i + 1, j + val(k + 1) - val(k), k + 1) = k, q.push({i + 1, j + val(k + 1) - val(k), k + 1}), true);
		}
		putchar('\n'), F.clear();
	}
	#undef f
	#undef val
}
inline void solve()
{
	read(n), read(m), readstr(s);
	if (task2::chkspecial())
		return task2::solve();
	if (n <= 15)
		return task1::solve();
}
int main()
{
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	for (read(sid), read(T); T; --T)
		solve();
	fclose(stdin), fclose(stdout);
	return 0;
}