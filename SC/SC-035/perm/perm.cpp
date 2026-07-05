#include <set>
#include "perm.h"
#include <cstdio>
#include <vector>
std::vector<int> a;
std::set<int> p;
int sid, T;
void init(int ssid, int TT) { sid = ssid, T = TT; }
std::vector<int> perm(int n)
{
	a.clear(), a.resize(n), p.clear();
	for (int &i : a)
		i = -1;
	int l = 0, r = n - 1, mid;
	if (sid == 9 || sid == 10 || query(0, 0))
		l = r = 0;
	else
		while (l < r)
			if (query(0, mid = (l + r) >> 1))
				r = mid;
			else
				l = mid + 1;
	for (int i = 0; i < n; ++i)
		p.insert(i);
	p.erase(l), a[l] = 0;
	int cur = 1, nxt = 0;
	while (!l || r < n)
	{
		if (r < n - 1 && (!l || query(0, r) <= cur))
		{
			++r;
			while (r < n - 1 && (nxt = query(l, r)) <= cur)
				++r;
			a[r] = cur, p.erase(r), r == n - 1 && (nxt = query(l, r));
		}
		else
		{
			--l;
			while (l && (nxt = query(l, r)) <= cur)
				--l;
			a[l] = cur, p.erase(l), !l && (nxt = query(l, r));
		}
		std::set<int>::iterator it = p.upper_bound(l);
		for (int i = cur + 1; i < nxt; ++i)
			a[*it] = i, it = p.erase(it);
		cur = nxt;
		if (nxt == n)
			break;
	}
	return a;
}