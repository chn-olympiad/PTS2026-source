#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int c , t , n;
namespace Sol1
{
	const int N = 25;
	int l[N] , r[N];
	bool vis[N] , vis2[N];
	vector <int> solve ()
	{
		vector <int> p;
		for (int i = 0;i <= n;i ++) l[i] = 0 , r[i] = n - 1;
		for (int i = 0;i < n;i ++) p.push_back (0);
		memset (vis , 0 , sizeof vis);
		memset (vis2 , 0 , sizeof vis2);
		for (int i = 0;i < n;i ++)
		{
			int lst = 0;
			for (int j = i;j < n;j ++)
			{
				int w = query (i , j);
				if (w) l[w - 1] = max (l[w - 1] , i) , r[w - 1] = min (r[w - 1] , j);
				if (!vis2[lst] && lst != w) vis2[lst] = 1 , p[j] = lst , vis[j] = 1 , lst = w;
			}
		}
		for (int i = n - 2;i >= 0;i --) l[i] = max (l[i] , l[i + 1]) , r[i] = min (r[i] , r[i + 1]);
		for (int i = 0;i < n;i ++) if (!vis2[i])
		{
			for (int j = l[i];j <= r[i];j ++) if (!vis[j])
			{
				vis[j] = 1;
				p[j] = i;
				break;
			}
		}
		return p;
	}
}
namespace Sol2
{
	const int N = 3e4 + 5;
	bool vis[N] , vis2[N];
	vector <int> solve ()
	{
		vector <int> p;
		for (int i = 0;i < n;i ++) p.push_back (0);
		memset (vis , 0 , sizeof vis);
		memset (vis2 , 0 , sizeof vis);
		vis[0] = vis2[0] = 1;
		int lst = 1;
		for (int j = 1;j < n;j ++)
		{
			int w = query (0 , j);
			if (!vis2[lst] && lst != w) vis2[lst] = 1 , p[j] = lst , vis[j] = 1 , lst = w;
		}
		int mx = 0;
		for (int i = 1;i < n;i ++) if (!vis2[i])
		{
			while (vis[mx]) mx ++;
			p[mx] = i;
			vis[mx] = 1;
		}
		return p;
	}
}
namespace Sol3
{
	const int N = 3e4 + 5;
	int qr[N] , l[N] , r[N] , id[N];
	bool vis[N];
	bool cmp (int x , int y)
	{
		if (r[x] - l[x] == r[y] - l[y]) return l[x] < l[y];
		return r[x] - l[x] < r[y] - l[y];
	}
	vector <int> solve ()
	{
		vector <int> p;
		for (int i = 0;i < n;i ++) p.push_back (-1) , qr[i] = -1 , vis[i] = 0 , l[i] = -1 , r[i] = n;
		l[n - 1] = 0 , r[n - 1] = n - 1;
		int l_ = 0 , r_ = n - 1 , mid;
		while (l_ < r_)
		{
			mid = (l_ + r_) >> 1;
			qr[mid] = query (0 , mid);
			if (qr[mid]) r_ = mid;
			else l_ = mid + 1;
		}
		vis[0] = 1;
		p[r_] = 0;
		int q0 = 0;
		if (r_ < n - 1)
		{ 
			q0 = qr[r_] == -1 ? query (0 , r_) : qr[r_];
			int lst = q0;
			if (lst) r[lst - 1] = min (r[lst - 1] , r_);
			for (int i = r_ + 1;i < n - 1;i ++)
			{
				int w = qr[i] == -1 ? query (0 , i) : qr[i];
				if (w) r[w - 1] = min (r[w - 1] , i);
				if (lst != w) p[i] = lst , vis[lst] = 1 , lst = w;
			}
			p[n - 1] = lst;
			vis[lst] = 1;
		}
		if (r_ > 0)
		{
			int lst;
			if (q0 > 1) lst = 1;
			else lst = query (r_ , n - 1);
			if (lst) l[lst - 1] = max (l[lst - 1] , r_);
			for (int i = r_ - 1;i > 0;i --)
			{
				int w = query (i , n - 1);
				if (w) l[w - 1] = max (l[w - 1] , i);
				if (lst != w) p[i] = lst , vis[lst] = 1 , lst = w;
			}
			p[0] = lst;
			vis[lst] = 1;
		}
		for (int i = n - 2;i >= 0;i --)
			l[i] = max (l[i] , l[i + 1]) , r[i] = min (r[i] , r[i + 1]);
		set <int> S;
		for (int i = 0;i < n;i ++) if (p[i] == -1) S.insert (i);
		for (int i = 0;i < n;i ++) if (!vis[i]) 
		{
			int ps = *S.lower_bound (l[i]);
			S.erase (ps);
			p[ps] = i;
		}
		return p;
	}
}
void init(int x, int y)
{c = x , t = y;}
std::vector<int> perm(int x) {
	n = x;
    if (1 <= c && c <= 3) return Sol1::solve ();
    else if (9 <= c && c <= 10) return Sol2::solve ();
    else return Sol3::solve ();
}
