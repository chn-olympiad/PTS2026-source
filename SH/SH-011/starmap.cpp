#include "starmap.h"
#include<bits/stdc++.h>
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
# define ep emplace_back
# define N 505
using namespace std;
void init(int c, int t) {
    return;
}

int to[N][N];
int x[N];
int num[200005][3], cnt, d[N];
vector < int > tmp;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	// cerr << n << ' ' << m << ' ' << k << ' ' << p << endl;
	cnt = 0;
	memset(to, 0, sizeof(to)), memset(d, 0, sizeof(d));
	rep(i, 0, m - 1) ++d[u[i]], ++d[v[i]], to[u[i]][v[i]] = to[v[i]][u[i]] = 1;



	if (k % 4 == 2) {report(n * (n - 1) / 2); return;}
	if (k % 4 == 3 && k != 3)
	{
		int ans = n * (n - 1);
		rep(i, 1, n) if ((d[i] + n - 1) & 1) --ans;
		report(ans / 2); return;
	}
	if (k % 4 == 0) {report(n * (n - 1) / 2 - ((n * (n - 1) / 2 + m) & 1)); return;}

	rep(i, 1, n)
	{
		int v = 0, w = 0;
		rep(j, 1, n) if (!to[i][j] && j != i) 
		{
			if (!v) v = j;
			else
			{
				w = j;
				num[++cnt][0] = i, num[cnt][1] = v, num[cnt][2] = w;
				d[i] += 2, d[v] += 2 - 2 * to[v][w], d[w] += 2 - 2 * to[v][w];
				rep(i, 0, 2) rep(j, 0, 2) if (i != j) to[num[cnt][i]][num[cnt][j]] ^= 1;
				v = 0, w = 0;
			}
		}
	}
	if (k == 3)
	{
		int ans = 0;
		rep(i, 1, n) ans += d[i];// cerr << d[i] <<  ' ';
		report(ans / 2);
		rep(i, 1, cnt) {tmp.clear(); rep(j, 0, 2) tmp.ep(num[i][j]); invert(tmp);}
		return;
	}
	//k == 4 * t + 1
	int ans = 0;
	rep(i, 1, n) ans += d[i];
	ans /= 2;
	if (cnt & 1) {if (ans == n * (n - 1) / 2) ans -= 3; else ans -= 1;}
	report(ans);
}
