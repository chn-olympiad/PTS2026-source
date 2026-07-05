/*n*log(n)
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c, t, cnt;
void init(int c, int t)
{
	::c = c;
	::t = t;
	return;
}
vector<int>perm(int n)
{
	cnt++;
	vector<int>ans(n, -1);
	vector<int>fa(n + 1);
	for (int i = 0; i <= n; i++)
		fa[i] = i;
	auto find = [&](int x, auto find) -> int
	{
		return x == fa[x] ? x : fa[x] = find(fa[x], find);
	};
	auto unionn = [&](int x, int y) -> void
	{
		x = find(x, find);
		y = find(y, find);
		if (x != y)
			fa[x] = y;
		return;
	};
	int l = -1, r = n;
	while (l + 1 < r)
	{
		int mid = (l + r) >> 1;
		if (query(0, mid))
			r = mid;
		else
			l = mid;
	}
	ans[r] = 0;
	int L = -1, R = r;
	while (L + 1 < R)
	{
		int mid = (L + R) >> 1;
		if (query(mid, r) > 1)
			L = mid;
		else
			R = mid;
	}
	if (L == -1)
	{
		L = r;
		R = n;
		while (L + 1 < R)
		{
			int mid = (L + R) >> 1;
			if (query(r, mid) > 1)
				R = mid;
			else
				L = mid;
		}
		L = R;
	}
	ans[L] = 1;
	l = L;
	if (l > r)
		swap(l, r);
	int tmp = query(l, r), maxi = tmp;
	L = l + 1;
	R = r - 1;
	unionn(l, l + 1);
	unionn(r, r + 1);
	while (tmp > 2)
	{
		unionn(L, L + 1);
		ans[L] = tmp - 1;
		L++;
		tmp--;
	}
	for (int i = maxi; i < n; i = maxi)
	{
		int lt = -1, rt = l;
		while (lt + 1 < rt)
		{
			int mid = (lt + rt) >> 1;
			if (query(mid, r) > i)
				lt = mid;
			else
				rt = mid;
		}
		if (lt == -1)
		{
			lt = r;
			rt = n;
			while (lt + 1 < rt)
			{
				int mid = (lt + rt) >> 1;
				if (query(l, mid) > i)
					rt = mid;
				else
					lt = mid;
			}
			lt = rt;
		}
		// if (lt == n)
		// {
		// 	cerr << i << ' ' << lt << " No!\n";
		// 	cerr << cnt << ":\n";
		// 	for (auto& x : ans)
		// 		cerr << x << ' ';
		// 	cerr << '\n';
		// 	cerr << query(l, r) << '\n';
		// }
		int tmp = query(min(l, lt), max(r, lt)),
			tmp1 = tmp;
		ans[lt] = i;
		l = min(l, lt);
		r = max(r, lt);
		L = l + 1;
		R = r - 1;
		unionn(lt, lt + 1);
		while (tmp > max(maxi, i + 1))
		{
			// cerr << L << ' ' << ans[L] << '\n';
			if (ans[L] != -1)
				L = find(L, find);
			// cerr << L << ' ' << ans[L] << '\n';
			ans[L] = tmp - 1;
			unionn(L, L + 1);
			tmp--;
			// cerr << cnt << ":\n";
			// for (auto& x : ans)
			// 	cerr << x << ' ';
			// cerr << '\n';
		}
		maxi = max(maxi, tmp1);
		maxi = max(maxi, i + 1);
		// cerr << cnt << ":\n";
		// for (auto& x : ans)
		// 	cerr << x << ' ';
		// cerr << '\n';
	}
	// cerr << cnt << ":\n";
	// for (auto& x : ans)
	// 	cerr << x << ' ';
	// cerr << '\n';
	return ans;
}
/*//*
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c, t, cnt;
void init(int c, int t)
{
	::c = c;
	::t = t;
	return;
}
vector<int>perm(int n)
{
	cnt++;
	vector<int>ans(n, -1), a(n, -1);
	set<int>s;
	int l = 0, r = n - 1, maxi = 0;
	bool f1 = false, f2 = false;
	while (l < r)
	{
		int tmp = -1;
		while (!f1)
		{
			if (!f1)
			{
				tmp = query(l + 1, r);
				// cerr << l << ' ' << r << '\n';
				if (!s.count(tmp))
				{
					ans[l] = tmp;
					s.insert(tmp);
					a[tmp] = l;
				}
				if (tmp == maxi)
				{
					f1 = true;
					maxi++;
				}
			}
			if (!f1)
				l++;
			while (s.count(maxi))
			{
				int tmp = a[maxi++];
				if (l > tmp)
				{
					l = tmp;
					f1 = true;
				}
				if (r < tmp)
				{
					r = tmp;
					f2 = true;
				}
			}
		}
		while (!f2)
		{
			if (!f2)
			{
				tmp = query(l, r - 1);
				if (!s.count(tmp))
				{
					ans[r] = tmp;
					s.insert(tmp);
					a[tmp] = r;
				}
				if (tmp == maxi)
				{
					f2 = true;
					maxi++;
				}
			}
			if (!f2)
				r--;
			while (s.count(maxi))
			{
				int tmp = a[maxi++];
				if (l > tmp)
				{
					l = tmp;
					f1 = true;
				}
				if (r < tmp)
				{
					r = tmp;
					f2 = true;
				}
			}
			// cerr << l << ' ' << r << ' ' << f1
			// 	<< ' ' << f2 << ":\n";
			// for (auto& x : ans)
			// 	cerr << x << ' ';
			// cerr << '\n';
			// while (true);
		}
		if (f1 && f2)
		{
			break;
		}
	}
	int cnt = 0;
	for (int i = 0; i < n; i++)
		if (!s.count(i))
		{
			while (ans[cnt] != -1)
				cnt++;
			ans[cnt] = i;
		}
	for (auto& x : ans)
		cerr << x << ' ';
	cerr << '\n';
	return ans;
}
/*//*
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c, t, cnt;
void init(int c, int t)
{
	::c = c;
	::t = t;
	return;
}
vector<int>perm(int n)
{
	cnt++;
	vector<int>ans(n, -1), a(n, -1), b(n, -1), c(n, -1);
	set<int>s;
	int l = 0, r = n - 1;
	b[0] = c[n - 1] = query(0, n - 1);
	while (l < n - 1)
	{
		int tmp = b[l + 1] = query(l + 1, n - 1);
		if (!s.count(tmp) && tmp < b[l])
		{
			s.insert(tmp);
			ans[l] = tmp;
		}
		else
			break;
		l++;
	}
	while (r)
	{
		int tmp = c[r - 1] = query(0, r - 1);
		if (!s.count(tmp) && tmp < c[r])
		{
			s.insert(tmp);
			ans[r] = tmp;
		}
		else
			break;
		r--;
	}
	while (l < r)
	{
		int tmp = b[l + 1] = query(l + 1, r);
		if (!s.count(tmp))
		{
			s.insert(tmp);
			ans[l] = tmp;
		}
		l++;
	}
	while (l < r)
	{
		int tmp = c[r - 1] = query(l, r - 1);
		if (!s.count(tmp))
		{
			s.insert(tmp);
			ans[r] = tmp;
		}
		r--;
	}
	int cnt = 0;
	for (int i = 0; i < n; i++)
		if (!s.count(i))
		{
			while (ans[cnt] != -1)
				cnt++;
			ans[cnt] = i;
		}
	for (auto& x : ans)
		cerr << x << ' ';
	cerr << '\n';
	return ans;
}
// --省1/2！！！-- */
// /*
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int c, t, cnt;
void init(int c, int t)
{
	::c = c;
	::t = t;
	return;
}
map<pair<int, int>, int>mp;
int ask(int l, int r)
{
	if (mp.count({ l,r }))
		return mp[{l, r}];
	return mp[{l, r}] = query(l, r);
}
vector<int>perm(int n)
{
	cnt++;
	mp.clear();
	vector<int>ans(n, -1);
	vector<int>fa(n + 1);
	for (int i = 0; i <= n; i++)
		fa[i] = i;
	auto find = [&](int x, auto find) -> int
	{
		return x == fa[x] ? x : fa[x] = find(fa[x], find);
	};
	auto unionn = [&](int x, int y) -> void
	{
		x = find(x, find);
		y = find(y, find);
		if (x != y)
			fa[x] = y;
		return;
	};
	int l = -1, r = n;
	while (l + 1 < r)
	{
		int mid = (l + r) >> 1;
		if (ask(0, mid))
			r = mid;
		else
			l = mid;
	}
	ans[r] = 0;
	int L = -1, R = max(r + 1, n - r);
	while (L + 1 < R)
	{
		int mid = (L + R) >> 1;
		if (ask(max<int>(0, r - mid),
			min<int>(n - 1, r + mid)) > 1)
			R = mid;
		else
			L = mid;
	}
	if (ask(max<int>(0, r - R), r) > 1)
		L = max<int>(0, r - R);
	else
		L = min<int>(n - 1, r + R);
	ans[L] = 1;
	l = L;
	if (l > r)
		swap(l, r);
	int tmp = ask(l, r), maxi = tmp;
	L = l + 1;
	R = r - 1;
	unionn(l, l + 1);
	unionn(r, r + 1);
	while (tmp > 2)
	{
		unionn(L, L + 1);
		ans[L] = tmp - 1;
		L++;
		tmp--;
	}
	for (int i = maxi; i < n; i = maxi)
	{
		int lt = 0, rt = max(l + 1, n - r);
		while (lt + 1 < rt)
		{
			int mid = (lt + rt) >> 1;
			if (ask(max<int>(0, l - mid),
				min<int>(n - 1, r + mid)) > i)
				rt = mid;
			else
				lt = mid;
		}
		if (ask(max<int>(0, l - rt), r) > i)
			lt = max<int>(0, l - rt);
		else
			lt = min<int>(n - 1, r + rt);
		// int lt = -1, rt = l;
		// while (lt + 1 < rt)
		// {
		// 	int mid = (lt + rt) >> 1;
		// 	if (ask(mid, r) > i)
		// 		lt = mid;
		// 	else
		// 		rt = mid;
		// }
		// if (lt == -1)
		// {
		// 	lt = r;
		// 	rt = n;
		// 	while (lt + 1 < rt)
		// 	{
		// 		int mid = (lt + rt) >> 1;
		// 		if (ask(l, mid) > i)
		// 			rt = mid;
		// 		else
		// 			lt = mid;
		// 	}
		// 	lt = rt;
		// }
		// if (lt == n)
		// {
		// 	cerr << i << ' ' << lt << " No!\n";
		// 	cerr << cnt << ":\n";
		// 	for (auto& x : ans)
		// 		cerr << x << ' ';
		// 	cerr << '\n';
		// 	cerr << ask(l, r) << '\n';
		// }
		int tmp = ask(min(l, lt), max(r, lt)),
			tmp1 = tmp;
		ans[lt] = i;
		l = min(l, lt);
		r = max(r, lt);
		L = l + 1;
		R = r - 1;
		unionn(lt, lt + 1);
		while (tmp > max(maxi, i + 1))
		{
			// cerr << L << ' ' << ans[L] << '\n';
			if (ans[L] != -1)
				L = find(L, find);
			// cerr << L << ' ' << ans[L] << '\n';
			ans[L] = tmp - 1;
			unionn(L, L + 1);
			tmp--;
			// cerr << cnt << ":\n";
			// for (auto& x : ans)
			// 	cerr << x << ' ';
			// cerr << '\n';
		}
		maxi = max(maxi, tmp1);
		maxi = max(maxi, i + 1);
		// cerr << cnt << ":\n";
		// for (auto& x : ans)
		// 	cerr << x << ' ';
		// cerr << '\n';
	}
	// cerr << cnt << ":\n";
	// for (auto& x : ans)
	// 	cerr << x << ' ';
	// cerr << '\n';
	return ans;
}
// */