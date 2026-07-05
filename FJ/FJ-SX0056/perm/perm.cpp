#include <bits/stdc++.h>
#include "perm.h"

using namespace std;

namespace myspace
{

int cid;

void init(int c, int t)
{
	cid = c;
}

const int N = 30008;
int n;
bool rev;
map<int, int> cache;

int myquery(int l, int r)
{
	if(rev)
	{
		swap(l, r);
		l = n - l - 1, r = n - r - 1;
	}
	int id = l * N + r;
	if(cache.count(id))
		return cache[id];
	return cache[id] = query(l, r);
}

namespace sqB
{


void perm(int pos0, vector<int>& p)
{
	int l = pos0, r = pos0, mex = 1;
	while(0 < l || r < n - 1)
	{
		if(l == 0 || myquery(l - 1, r) == mex)
			p[++r] = mex;
		else
			p[--l] = mex;
		++mex;
	}
}

}

vector<int> perm(int _n)
{
	rev = false;
	n = _n;
	cache.clear();

	int pos0;
	vector<int> p(n, -1);

	if(9 <= cid && cid <= 10)
	{
		pos0 = 0;
		goto skip_get_pos0;
	}

	if(query(0, (n - 1) / 2) == 0)
		rev = true;

	{
		int l = 0, r = (n - 1) / 2;
		while(l <= r)
		{
			const int mid = (l + r) >> 1;
			if(myquery(mid, n - 1))
				l = mid + 1;
			else
				r = mid - 1;
		}
		pos0 = r;
	}

skip_get_pos0:

	p[pos0] = 0;

	int l = pos0, r = pos0, mex = 1;
	vector<int> tofill;

	if(11 <= cid && cid <= 12)
	{
		sqB::perm(pos0, p);
		goto ret;
	}

	while(0 < l || r < n - 1)
	{
		if(myquery(l, n - 1) != mex)
		{
			while(r < n - 1)
			{
				++r;
				int qres = myquery(l, r);
				if(qres != mex)
				{
					p[r] = mex;
					for(int v = mex + 1; tofill.size() && v < qres; tofill.pop_back())
					{
						int i = tofill.back();
						p[i] = v++;
					}
					mex = qres;
					break;
				}
				else
					tofill.push_back(r);
			}
		}
		else
		{
			while(l > 0)
			{
				--l;
				int qres = myquery(l, r);
				if(qres != mex)
				{
					p[l] = mex;
					for(int v = mex + 1; tofill.size() && v < qres; tofill.pop_back())
					{
						int i = tofill.back();
						p[i] = v++;
					}
					mex = qres;
					break;
				}
				else
					tofill.push_back(l);
			}
		}
	}

ret:

	if(rev)
		reverse(p.begin(), p.end());

	// for(int i = 0; i < n; i++)
	// 	fprintf(stderr, "%d%c", p[i], " \n"[i == n - 1]);

	return p;
}

}

void init(int c, int t)
{
	return myspace::init(c, t);
}

vector<int> perm(int n)
{
	return myspace::perm(n);
}