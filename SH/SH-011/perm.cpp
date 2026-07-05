#include "perm.h"
#include<bits/stdc++.h>
# define rep(i, j, k) for (int i = j; i <= k; ++i)
# define per(i, j, k) for (int i = j; i >= k; --i)
using namespace std;

void init(int c, int t) {
    return;
}
int p[10005], numl, numr, minnl, minnr, pos, ok[10005];
vector < int > ans;
std::vector<int> perm(int n) {
	ans.clear();
	minnl = minnr = 1000000, numl = numr = 0, pos = n - 1;
	memset(p, 0, sizeof(p)); memset(ok, 0, sizeof(ok));
	rep(i, 1, n - 1)
	{
		if (minnl < minnr)
		{
			int x = query(0, n - numr - 2);// cerr << x << endl;
			if (x >= minnr)
			{
				while (ok[pos]) --pos;
				p[n - numr - 1] = pos, ok[pos] = 1;
			}
			else p[n - numr - 1] = x, ok[x] = 1;
			minnr = min(minnr, p[n - numr - 1]), ++numr;
		}
		else
		{
			int x = query(numl + 1, n - 1);// cerr << x << endl;
			if (x >= minnl)
			{
				while (ok[pos]) --pos;
				p[numl] = pos, ok[pos] = 1;
			}
			else p[numl] = x, ok[x] = 1;
			minnl = min(minnl, p[numl]), ++numl;
		}
	//	rep(i, 0, n - 1) cerr << p[i] << ' '; cerr << endl;
	}
	while (ok[pos]) pos--;
	p[numl] = pos;
	ans.clear();
	rep(i, 0, n - 1) ans.push_back(p[i]);//, cerr << p[i] << ' '; cerr << endl;
	return ans;
}
