#include <vector>
#include <algorithm>
//#include <cassert>
//#include <iostream>
#include "perm.h"
using namespace std;

constexpr int MAXN = 3e4 + 5, MAXQ = 6e5 + 5;
int n;
int pos[MAXN], ans[MAXN];

struct Peter{
	int lp, rp;
	bool exist;
}ls[MAXN];
void build()
{
	for (int i = 0; i < n; i++)
	{
		ls[i].lp = i - 1;
		ls[i].rp = i + 1;
		ls[i].exist = true;
	}
	ls[0].lp = n;
	return;
}
void del(int id)
{
	ls[ls[id].lp].rp = ls[id].rp;
	ls[ls[id].rp].lp = ls[id].lp;
	ls[id].exist = false;
	return;
}

void init(int c, int t) { return; }

vector<int> perm(int n)
{
	::n = n;
	fill(ans, ans + n, -1);
	fill(pos, pos + n, 0);
	build();
	
	for (int i = 0; i < n; i++)
	{
		if (query(0, i))
		{
			pos[0] = i;
			ans[i] = 0;
			del(i);
			break;
		}
	}
	
//	int ctr = 0;
	 
	int cur = 1, l = pos[0], r = pos[0];
	while (cur < n)
	{
		if (query(0, r) > cur)
		{
			for (int nl = l - 1; nl >= 0; nl--)
			{
				int res = query(nl, r);
				if (res > cur)
				{
					for (int i = nl, tmp = cur; i <= r && tmp < res; i = ls[i].rp)
					{
//						ctr++;
//						assert(ans[i] == -1);
//						assert(ls[i].exist);
						ans[i] = tmp;
						pos[tmp] = i;
						tmp++;
						del(i);
					}
					cur = res;
					l = nl;
					break;
				}
			}
		}
		else
		{
			for (int nr = r + 1; nr < n; nr++)
			{
				int res = query(l, nr);
				if (res > cur)
				{
					for (int i = nr, tmp = cur; i >= l && tmp < res; i = ls[i].lp)
					{
//						ctr++;
//						assert(ans[i] == -1);
//						assert(ls[i].exist);
						ans[i] = tmp;
						pos[tmp] = i;
						tmp++;
						del(i);
					}
					cur = res;
					r = nr;
					break;
				}
			}
		}
		
//		cerr << "-> ";
//		for (int i = 0; i < n; i++)
//		{
//			if (ans[i] == -1) cerr << '-' << ' ';
//			else cerr << ans[i] << ' ';
//		}
//		cerr << '\n';
	}
//	cerr << "x" << ctr << '\n';
	
//	cerr << "=> ";
//	for (int i = 0; i < n; i++)
//		cerr << ans[i] << ' ';
//	cerr << '\n';
	return vector<int>(ans, ans + n);
}