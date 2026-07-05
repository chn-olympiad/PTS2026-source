#include <bits/stdc++.h>
typedef long long LL;
typedef unsigned long long ULL;
typedef std::pair<int, int> pii;
#define fi first
#define se second
#define MP std::make_pair
bool _Mst;
//char buf[1 << 20], *p1 = 0, *p2 = 0;
//#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), (p1 == p2)) ? 0 : (*p1++))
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
int Len;
struct BS
{
	ULL a[50];
	void reset(){ memset(a, 0, (Len + 1) << 3); }
	void set(int x){ a[x >> 6] |= 1ull << (x & 63); }
	void operator|=(const BS &x)
	{ for (int i = 0; i <= Len; i++) a[i] |= x.a[i]; }
	void operator<<=(int x)
	{
		int y = x >> 6; x &= 63;
		if (y)
		{
			for (int i = Len; i >= y; i--) a[i] = a[i - y];
			memset(a, 0, y << 3);
		}
		if (!x) return ;
		ULL lst = 0;
		for (int i = 0; i <= Len; i++)
		{
			ULL tmp = a[i] >> (64 - x);
			a[i] = a[i] << x | lst;
			lst = tmp;
		}
	}
	friend BS operator<<(const BS &x, int y)
	{
		BS tmp; tmp = x, tmp <<= y;
		return tmp;
	}
	void operator=(const BS &x)
	{ memcpy(a, x.a, (Len + 1) << 3); }
	int test(int x){ return a[x >> 6] >> (x & 63) & 1; }
} ;
int Tid, Tcnt;
int n, K;
char s[205];
void subtask0()
{
	if (n == 1) return printf("Impossible\n"), void();
	if (n == 2)
	{
		if (K == 1) printf("Impossible\n");
		else
		{
			for (int i = 1; i <= K; i++) putchar('0');
			putchar('\n');
		}
		return ;
	}
	static BS f[1505][205][2];
	f[0][0][0].set(0);
	for (int i = 1; i <= std::min(K, 1500); i++)
	{
		for (int j = 0; j <= n; j++)
			f[i][j][0].reset(), f[i][j][1].reset();
		for (int j = 0; j <= n; j++)
			for (int o : {0, 1})
			{
				f[i][0][o] |= f[i - 1][j][o];
				if (j >= n - 1) f[i][n][1] |= f[i - 1][j][o] << (n - 1);
				else f[i][j + 1][o] |= f[i - 1][j][o] << (j + 1);
			}
		for (int j = 0; j <= n; j++)
			if (f[i][j][1].test(K))
			{
				int pj = j, pk = K, po = 1;
				for (int pi = i; pi; pi--)
				{
					for (int tj = 0; tj <= n; tj++)
						for (int to : {0, 1})
						{
							if (!pj && to == po && f[pi - 1][tj][to].test(pk))
							{ putchar('1'); pj = tj; goto out; }
							if (tj >= n - 1 && pk >= n - 1 && pj == n && po == 1 && f[pi - 1][tj][to].test(pk - (n - 1)))	
							{ putchar('0'); pj = tj, po = to, pk -= n - 1; goto out; }
							if (tj < n - 1 && pk >= tj + 1 && pj == tj + 1 && po == to && f[pi - 1][tj][to].test(pk - (tj + 1)))	
							{ putchar('0'); pj = tj, po = to, pk -= tj + 1; goto out; }
						}
					out:;
				}
				putchar('\n'); return ;
			}
	}
	printf("Impossible\n");
}
const int MAXS = 17000;
int N = 0;
int id[205][205][2][3];
int lcp[205][205];
int tran[MAXS][2], val[MAXS];
std::vector<int> dest;
int getId(char t[], int len, int o)
{
	static int lcp[300], z[300];
	z[1] = 0;
	for (int i = 2, l = 1, r = 1; i <= len; i++)
	{
		z[i] = (i > r ? 0 : std::min(r - i + 1, z[i - l + 1]));
		while (i + z[i] <= len && t[i + z[i]] == t[1 + z[i]]) z[i]++;
		if (i + z[i] - 1 > r) r = i + z[i] - 1, l = i;
	}
	for (int i = 1, l = 0, r = 0; i <= n; i++)
	{
		lcp[i] = (i > r ? 0 : std::min(r - i + 1, z[i - l + 1]));
		while (i + lcp[i] <= n && 1 + lcp[i] <= len && s[i + lcp[i]] == t[1 + lcp[i]]) lcp[i]++;
		if (i + lcp[i] - 1 > r) r = i + lcp[i] - 1, l = i;
	}
	int p = 1;
	for (int i = 2; i <= n; i++)
		if (lcp[i] > lcp[p]) p = i;
	int l = p, r = p + lcp[p] - 1;
	o |= (lcp[p] == n);
	int c = lcp[p] < len ? t[lcp[p] + 1] - '0' : 2;
	return id[l][r][o][c];
}
void init()
{
	memset(lcp, 0, sizeof lcp);
	for (int i = n; i; i--)
		for (int j = n; j; j--)
			if (s[i] == s[j]) lcp[i][j] = lcp[i + 1][j + 1] + 1;
			else lcp[i][j] = 0;
	memset(id, 0, sizeof id);
	memset(tran, 0, sizeof tran);
	dest.clear();
	N = 0;
	for (int l = 1; l <= n; l++)
		for (int r = l - 1; r <= n; r++)
		{
			int len = r - l + 1;
			bool flg = false;
			for (int i = 1; i < l; i++)
				if (lcp[i][l] >= len) flg = true;
			if (flg) continue;
			for (int o : {0, 1})
			{
				if (!o && len == n) continue;
				for (int c = 0; c <= 1; c++)
				{
					bool flg = false;
					for (int p = l; p + len <= n; p++)
						if (lcp[p][l] >= len && s[p + len] == c + '0')
						{ flg = true; break; }
					if (flg) continue;
					if (c == 2 && o && len < n) continue;
					id[l][r][o][c] = ++N;
//					assert(N < MAXS);
				}
			}
		}
//	fprintf(stderr, "!!%d\n", N);
//	return;
	static char t[300];
	for (int l = 1; l <= n; l++)
		for (int r = l - 1; r <= n; r++)
			for (int o : {0, 1}) for (int c : {0, 1}) if (id[l][r][o][c])
			{
				int x = id[l][r][o][c];
				int len = std::min(lcp[l][1], r - l + 1);
				if (len < n && ((len < r - l + 1 && s[l + len] < s[1 + len]) || (len == r - l + 1 && c != 2 && c < s[1 + len] - '0')))
					val[x] = -1;
				else val[x] = std::min(n - 1, len);
				if (o == 1) dest.push_back(x);
//				printf("id(%d,%d,%d,%d)=%d val=%d\n", l, r, o, c, x, val[x]);
				for (int a : {0, 1})
				{
					int cur = 0; t[++cur] = a + '0';
					for (int i = l; i <= r; i++) t[++cur] = s[i];
					if (c < 2) t[++cur] = c + '0';
					tran[x][a] = getId(t, cur, o);
				} 
			}
//	assert(id[1][0][0][2]);
}
pii start[205][205][2];
int count(int l, int r)
{
	int res = 0;
	for (int i = l; i <= r; i++)
	{
		int len = std::min(lcp[i][1], r - i + 1);
		if (len < n && len < r - l + 1 && s[i + len] < s[1 + len]) res += r - i + 1;
		else res += std::min(len, n - 1);
	}
	return res;
}
BS f[251][MAXS];
void solve()
{
	static char t[300];
	int lim = 250;
	for (int i = 1; i <= lim; i++)
		for (int j = 1; j <= N; j++) 
			f[i][j].reset();
	for (int l = 1; l <= n; l++)
		for (int r = l - 1; r <= n; r++)
		{
			int v = count(l, r);
			for (int c : {0, 1})
			{
				int cur = 0; t[++cur] = c + '0';
				for (int i = l; i <= r; i++) t[++cur] = s[i];
				int x = getId(t, cur, l == 1 && r == n);
				int k = v + (val[x] == -1 ? r - l + 2 : val[x]);
				if (x && k <= K) 
				{
					f[r - l + 2][x].set(k);
					start[l][r][c] = MP(x, v);
				}
				else start[l][r][c] = MP(-1, -1);
			}
		}
//	f[0][id[1][0][0][2]].set(0);
	for (int i = 1; i <= lim; i++)
	{
		for (int j = 1; j <= N; j++)
			for (int o : {0, 1}) if (tran[j][o])
			{
				int y = tran[j][o];
				int dlt = val[y] == -1 ? i : val[y];
				f[i][y] |= f[i - 1][j] << dlt;
			}
//		printf("%d: %d\n", i, f[2][16].test(3));
		for (int x : dest) if (f[i][x].test(K))
		{
//			printf("!!%d %d\n", i, x);
			int tx = x, tk = K;
			for (int ti = i; ti; ti--)
			{
				int dlt = val[tx] == -1 ? ti : val[tx];
				assert(tk >= dlt), tk -= dlt;
				for (int y = 1; y <= N; y++)
					for (int o : {0, 1}) 
						if (tran[y][o] == tx && f[ti - 1][y].test(tk))
						{ putchar('0' + o); tx = y; goto out; }
				for (int l = 1; l + ti - 2 <= n; l++)
				{
					int r = l + ti - 2;
					for (int o : {0, 1}) if (start[l][r][o] == MP(tx, tk))
					{
						putchar('0' + o);
						for (int i = l; i <= r; i++) putchar(s[i]);
						putchar('\n'); return ;
					}
				}
				out: ;
			}
			putchar('\n');
			return ;
		}
	}
//	printf("%d %d %d %d %d\n", f[0][1].test(0), f[1][3].test(1), f[2][16].test(3), f[3][10].test(5), f[4][17].test(9));
	printf("Impossible\n");
}
void mian()
{
	n = read(), K = read(), scanf("%s", s + 1);
	Len = K >> 6;
	bool vld = true;
	for (int i = 1; i <= n; i++) vld &= (s[i] == '0');
	if (vld) return subtask0();
	init();
	solve();
}
bool _Med;
int main()
{
//	fprintf(stderr, "%lf\n", (&_Mst - &_Med) / 1024. / 1024.); 
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	for (Tid = read(), Tcnt = read(); Tcnt--; )
	{
		mian();
	}
	return 0;
}
