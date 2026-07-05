// perm

#include <bits/stdc++.h>
#include "perm.h"
//#include "grader.cpp" // !!!!!!!!!!!!!!!!!!!!!!

#define pii pair <int, int>

using namespace std;

vector <int> seq, vis;
vector <pii> blk;

inline void lound(int n, int &l, int &r, int &c)
{
	int s = 0, t = l - 1, tmp = 0, res = 0;
	int d = 0;
	while (s <= t)
	{
		int mid = s + t >> 1;
		tmp = query(mid, r);
		tmp > c ? d = mid, res = tmp, s = mid + 1 : t = mid - 1;
	}
	int f = res, b = 0;
	for (int i = c; i < f; i ++)
	{
		if (seq[d + i - c] != -1)
		{
			b = 1;
			break;
		}
		vis[seq[d + i - c] = i] = 1;
	}
	if (b == 0)
		for (int i = f; d + i - c < n; i ++)
		{
			if (seq[d + i - c] != -1)
				break;
			blk.push_back(make_pair(c, d + i - c));
		}
	c = f;
	l = d;
}

inline void round(int n, int &l, int &r, int &c)
{
	int s = r + 1, t = n - 1, tmp = 0, res = 0;
	int d = 0;
	while (s <= t)
	{
		int mid = s + t >> 1;
		tmp = query(l, mid);
		tmp > c ? d = mid, res = tmp, t = mid - 1 : s = mid + 1;
	}
	int f = query(l, d), b = 0;
	for (int i = c; i < f; i ++)
	{
		if (seq[d - i + c] != -1)
		{
			b = 1;
			break;
		}
		vis[seq[d - i + c] = i] = 1;
	}
	if (b == 0)
		for (int i = f; d - i + c >= 0; i ++)
		{
			if (seq[d - i + c] != -1)
				break;
			blk.push_back(make_pair(c, d - i + c));
		}
	c = f;
	r = d;
}

void init(int c, int t)
{
	return;
}

std::vector <int>  perm(int n)
{
	seq.clear(), seq.resize(n);
	vis.clear(), vis.resize(n);
	blk.clear();
	for (int i = 0; i < n; i ++)
	{
		vis[i] = 0;
		seq[i] = -1;
	}
	int l = 0, r = 0;
	int c = 1;
	for (int i = 0; i < n; i ++)
		if (query(i, i) == 1)
		{
			l = r = i;
			vis[0] = 1;
			seq[i] = 0;
			break;
		}
	while (l != 0 || r != n - 1)
	{
		int t = query(0, r);
		t > c ? lound(n, l, r, c) : round(n, l, r, c);
	}
	sort(blk.begin(), blk.end());
	for (int i = 0, j = 0; i < blk.size(); i ++)
	{
		while (j < n && vis[j] == 1) j ++;
		vis[j] = 1;
		seq[blk[i].second] = j;
	}
//	for (int i = 0; i < n; i ++)
//		clog << seq[i] << " ";
//	clog << endl;
	return seq;
}
