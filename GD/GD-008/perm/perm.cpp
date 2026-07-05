#include "perm.h"
#include <bits/stdc++.h> 
typedef std::pair<int, int> pii;
#define fi first
#define se second
#define MP std::make_pair

void init(int c, int t) 
{
	
}
const int MAXN = 30005;
std::vector<int> perm(int n) 
{
	std::vector<int> a(n, -1);
	int mex = n;
	int k = n - 1;
	for (; k > 0 && mex; k--)
	{
		int v = query(0, k - 1);
		if (v < mex) a[k] = v, mex = v;
	}
	if (mex) a[k] = 0;
	else k++;
	assert(a[k] == 0);
	mex = n;
	for (int i = 0; i < k; i++)
	{
		int v = query(i + 1, n - 1);
		if (v < mex) a[i] = v, mex = v;
	}
	static bool vis[MAXN];
	memset(vis, false, n);
	for (int i = 0; i < n; i++) if (~a[i]) vis[a[i]] = true;
	static pii p[MAXN]; int cur = 0;
	for (int i = k + 1; i < n; i++) if (~a[i])
	{
		for (int j = i - 1; a[j] == -1; j--)
			p[++cur] = MP(a[i], j);
	}
	for (int i = k - 1; i >= 0; i--) if (~a[i])
	{
		for (int j = i + 1; a[j] == -1; j++)
			p[++cur] = MP(a[i], j);
	}
	std::sort(p + 1, p + cur + 1);
	cur = 0;
	for (int i = 0; i < n; i++)
		if (!vis[i]) a[p[++cur].se] = i;
//	for (int i = 0; i < n; i++)
//		printf("%d%c", a[i], " \n"[i == n - 1]);
	return a;
}
