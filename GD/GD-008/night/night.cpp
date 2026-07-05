#include <bits/stdc++.h>
typedef long long LL;

char buf[1 << 20], *p1 = 0, *p2 = 0;
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), (p1 == p2)) ? 0 : (*p1++))
int read()
{
	int s = 0; int f = 1, c = getchar();
	for (; !isdigit(c); c = getchar()) f ^= (c == '-');
	for (; isdigit(c); c = getchar()) s = s * 10 + (c ^ 48);
	return f ? s : -s;
}
template<typename T> 
void write(T x, char end = '\n')
{
	if (x < 0) x = -x, putchar('-');
	static int d[100]; int cur = 0;
	do { d[++cur] = x % 10; } while (x /= 10);
	while (cur) putchar(48 ^ d[cur--]);
	putchar(end);
}

const int inf = 0x3f3f3f3f;
const LL INF =  0x3f3f3f3f3f3f3f3fll;
template<typename T> 
void Fmax(T &x, T y){ if (x < y) x = y; }
template<typename T> 
void Fmin(T &x, T y){ if (y < x) x = y; }

const int MOD = 998244353;
void Fplus(int &x, int y){ if ((x += y) >= MOD) x -= MOD; }
void Fminus(int &x, int y){ if ((x -= y) < 0) x += MOD; }
int fplus(int x, int y){ return ((x += y) >= MOD) ? x - MOD : x; }
int fminus(int x, int y){ return ((x -= y) < 0) ? x + MOD : x; }
int fpow(int x, int y = MOD - 2)
{
	int res = 1;
	for (; y; y >>= 1, x = (LL)x * x % MOD)
		if (y & 1) res = (LL)res * x % MOD;
	return res;
}
const int MAXN = 255;
int Tid, Tcnt;
int n, m, a[MAXN], b[MAXN];
void subtask1()
{
	for (int i = 1; i <= n; i++)
		b[1] ^= a[i];
	if (!b[1])
	{
		printf("Yes\n");
		for (int i = n; i > 1; i--)
			printf("1 ");
		printf("\n");
	}
	else printf("No\n");
}
std::deque<int> q;
void mian()
{
	n = read(), m = read();
	for (int i = 1; i <= n; i++) a[i] = read();
	for (int i = 1; i <= m; i++) b[i] = read();
	if (m == 1) return subtask1();
	int K = n - m;
	for (int s = 0; s < (1 << K); s++)
	{
		q.clear();
		for (int i = 1; i <= n; i++) q.push_back(a[i]);
		for (int i = 0; i < K; i++)
			if (s >> i & 1)
			{
				int x = q.back(); q.pop_back();
				x ^= q.back(), q.pop_back();
				q.push_front(x);
			}
			else
			{
				int x = q.front(); q.pop_front();
				x ^= q.front(), q.pop_front();
				q.push_back(x);
			}
		bool flg = true;
		for (int i = 0; i < m; i++)
			flg &= (q[i] == b[i + 1]);
		if (flg)
		{
			printf("Yes\n");
			for (int i = 0; i < K; i++)
				putchar('1' + (s >> i & 1)), putchar(' ');
			putchar('\n');
			return ;
		}
	}
	printf("No\n");
}
int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	for (Tid = read(), Tcnt = read(); Tcnt--; )
	{
		mian();
		
	}
	return 0;
}
