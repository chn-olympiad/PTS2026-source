#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int typ;
const int N = 3e4 + 10;
int l[N], r[N], ans[N], f[N];
bool vis[N];
void init(int c, int t) { typ = c; }
int find(int x)
{
	if (x ^ f[x]) f[x] = find(f[x]);
	return f[x];
}
std::vector<int> perm(int n)
{
	for (int i = 0; i <= n; i++) f[i] = i, vis[i] = false, l[i] = r[i] = -1, ans[i] = -1;
	if (typ == 11 || typ == 12)
	{
		int lb = 1, rb = n;
		while (lb <= rb - 1)
		{
			int rv = query(lb - 1, rb - 1 - 1), lv = query(lb + 1 - 1, rb - 1);
			ans[lb] = lv, ans[rb] = rv, lb++, rb--;
			if (lv < rv)
			{
				rv--;
				while (rv > lv) ans[rb--] = rv, rv--;
			}
			else
			{
				lv--;
				while (lv > rv) ans[lb++] = lv, lv--;
			}
		}
		if (lb == rb) ans[lb] = 0;
		vector<int> ret;
		for (int i = 1; i <= n; i++) ret.emplace_back(ans[i]);
		return ret;
	}
	if (typ == 9 || typ == 10)
		for (int i = 1; i < n; i++) l[i] = query(1 - 1, i - 1), r[i] = 0;
	else
	{
		int lb = 1, rb = n - 1, pos = -1;
		while (lb <= rb)
		{
			int mid = (lb + rb) >> 1;
			l[mid] = query(1 - 1, mid - 1);
			if (l[mid]) rb = mid - 1;
			else pos = mid, lb = mid + 1;
		}
		pos++, ans[pos] = 0;
		for (int i = 1; i < pos; i++) l[i] = 0;
		for (int i = 1; n - i + 1 > pos; i++) r[i] = 0;
		for (int i = 1; i < n; i += 2)
		{
			if (-1 == l[i]) l[i] = query(1 - 1, i - 1);
			if (-1 == r[i]) r[i] = query(n - i + 1 - 1, n - 1);
		}
		for (int i = 2; i + 1 < n; i += 2)
		{
			if (l[i - 1] == l[i + 1]) l[i] = l[i - 1];
			else l[i] = query(1 - 1, i - 1);
			if (r[i - 1] == r[i + 1]) r[i] = r[i - 1];
			else r[i] = query(n - i + 1 - 1, n - 1);
		}
	}
	l[n] = r[n] = n;
	for (int i = 2; i <= n; i++)
		if (l[i] ^ l[i - 1]) ans[i] = l[i - 1];
	for (int i = 2; i <= n; i++)
		if (r[i] ^ r[i - 1]) ans[n - i + 1] = r[i - 1];
	for (int i = 1; i <= n; i++) if (ans[i] != -1) vis[ans[i]] = true, f[i] = find(i + 1);
	for (int i = 0; i < n; i++)
		if (!vis[i])
		{
			int lf = lower_bound(l + 1, l + n + 1, i) - l, rt = lower_bound(r + 1, r + n + 1, i) - r;
			rt = n - rt + 1, swap(lf, rt);
			int pos = find(lf);
			f[pos] = find(pos + 1), ans[pos] = i, vis[i] = true; 
		}
	vector<int> ret;
	for (int i = 1; i <= n; i++) ret.emplace_back(ans[i]);
	return ret;
}
