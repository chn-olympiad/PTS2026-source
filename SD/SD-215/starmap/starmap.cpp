#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
int op;
bool b[502][502];
int s[17], tp;
int cz[15002][17], czs;
int a[250003], cnt, N, ans, ct, P, ctmx;
inline int C(int x)
{
	ans = 0;
	while(x)
	{
		if(x & 1) ++ ans;
		x >>= 1;
	}
	return ans;
}
inline void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	memset(b, 0, sizeof b);
	if(op <= 4)
	{
		czs = 0;
		for(int i = 0;i < m;++ i) b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
		cnt = 0, N = 1 << n;
		for(int i = (1 << k) - 1;i < N;++ i)
		{
			if(C(i) == k) a[++ cnt] = i;
		}
		while(1)
		{
			ctmx = 0;
			for(int i = 1;i <= cnt;++ i)
			{
				tp = ct = 0;
				for(int j = 1;j <= n;++ j) if((a[i] >> (j - 1)) & 1) s[++ tp] = j;
				for(int j = 1;j < k;++ j)
				{
					for(int K = j + 1;K <= k;++ K)
					{
						if(b[s[j]][s[K]]) -- ct;
						else ++ ct;
					}
				}
				ctmx = max(ctmx, ct);
				if(ctmx == ct) P = a[i];
			}
			if(ctmx > 0) ++ czs, m += ctmx;
			else break;
			tp = 0;
			for(int i = 1;i <= n;++ i) if((P >> (i - 1)) & 1) s[++ tp] = i;
			for(int i = 1;i < k;++ i)
			{
				for(int j = i + 1;j <= k;++ j)
				{
					b[s[i]][s[j]] ^= 1;
					b[s[j]][s[i]] ^= 1;
				}
			}
			for(int i = 1;i <= k;++ i) cz[czs][i] = s[i];
		}
		report(m);
		vector<int> S(k);
		for(int i = 1;i <= czs;++ i)
		{
			for(int j = 1;j <= k;++ j) S[j - 1] = cz[i][j];
			invert(S);
		}
		return;
	}
	if(op <= 7)
	{
		czs = 0;
		for(int i = 0;i < m;++ i) b[u[i]][v[i]] = b[v[i]][u[i]] = 1;
		for(int i = 1;i < n;++ i)
		{
			for(int j = i + 1;j < n;++ j)
			{
				if(b[i][j]) continue;
				for(int K = j + 1;K <= n;++ K)
				{
					if(b[i][K]) continue;
					if(b[j][K]) continue;
					++ czs;
					cz[czs][1] = i, cz[czs][2] = j, cz[czs][3] = K;
					m += 3;
					b[i][j] = b[j][i] = 1;
					b[i][K] = b[K][i] = 1;
					b[j][K] = b[K][j] = 1;
					if(czs == p)
					{
						i = j = K = n + 1;
						break;
					}
				}
			}
		}
//		cout << m << '\n';
		vector<int> S(3);
		if(czs == p)
		{
			report(m);
			for(int i = 1;i <= p;++ i)
			{
				S[0] = cz[i][1], S[1] = cz[i][2], S[2] = cz[i][3];
				invert(S);
			}
			return;
		}
		for(int i = 1;i < n;++ i)
		{
			for(int j = i + 1;j < n;++ j)
			{
				cnt = ct = a[0] = 0;
				for(int K = j + 1;K <= n;++ K)
				{
//					if(b[i][j] && (b[i][K] || b[j][K])) continue;
//					if(b[i][K] && (b[i][j] || b[j][K])) continue;
//					if(b[K][j] && (b[i][K] || b[j][i])) continue;
//					++ czs;
//					cz[czs][1] = i, cz[czs][2] = j, cz[czs][3] = K;
//					++ m;
//					b[i][j] ^= 1;
//					b[j][i] = b[i][j];
//					b[i][K] ^= 1;
//					b[K][i] = b[i][K];
//					b[K][j] ^= 1;
//					b[j][K] = b[K][j];
//					if(czs == p)
//					{
//						i = j = K = n + 1;
//						break;
//					}
					if(b[i][K] && b[j][K]) continue;
					if(b[i][K] || b[j][K]) a[0] = K;
					else a[++ cnt] = K;
				}
				for(int K = 1;K <= cnt;++ K)
				{
					b[i][a[K]] = b[a[K]][i] = b[j][a[K]] = b[a[K]][j] = 1;
					m += 2;
					++ czs;
					cz[czs][1] = i, cz[czs][2] = j, cz[czs][3] = a[K];
					if(czs == p)
					{
						i = n + 1, j = n + 1;
						if(K & 1) b[i][j] ^= 1, b[j][i] ^= 1;
						break;
					}
				}
				if(czs == p) break;
				if(cnt & 1) b[i][j] ^= 1, b[j][i] ^= 1;
				if(b[i][j] == 0 && a[0])
				{
					++ m;
					b[i][j] = b[j][i] = 1;
					b[i][a[0]] ^= 1, b[a[0]][i] ^= 1;
					b[j][a[0]] ^= 1, b[a[0]][j] ^= 1;
					++ czs;
					cz[czs][1] = i, cz[czs][2] = j, cz[czs][3] = a[0];
					if(czs == p)
					{
						i = n + 1;
						break;
					}
				}
			}
		}
		report(m);
		for(int i = 1;i <= czs;++ i)
		{
			S[0] = cz[i][1], S[1] = cz[i][2], S[2] = cz[i][3];
			invert(S);
		}
		return;
	}
}
inline void init(int c, int t)
{
	op = c;
	return;
}
