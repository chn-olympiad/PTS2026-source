#include "perm.h"
#include<bits/stdc++.h>
#define rep(i, l, r) for(int i = (l), i##KON = (r); i <= i##KON; ++i)
#define per(i, l, r) for(int i = (l), i##KON = (r); i >= i##KON; --i)
using namespace std;
constexpr int N{300005};
int n, pre[N], suf[N], s[N];
void init(int c, int t) {
    return;
}
int qry(int l, int r)
{
	return min(pre[r], suf[l]);
}
int f0()
{
	rep(i, 0, n - 1) if(pre[i])
		return i;
	return n - 1;
}
std::vector<int> perm(int n) {
    ::n = n;
    rep(i, 0, n - 1)
		pre[i] = query(0, i), suf[i] = query(i, n - 1);
	vector<int> ans(n);
	int l = f0(), r = l, top = 0;
	rep(i, 1, n - 1)
	{
		if(qry(l, r) > i)
			ans[s[top--]] = i;
		else if(pre[r] > i)
		{
			int x = l;
			per(k, 15, 0) if(x - (1 << k) >= 0 && qry(x - (1 << k), r) <= i)
				x -= 1 << k;
			ans[--x] = i;
			rep(j, x + 1, l - 1)
				s[++top] = j;
			l = x;
		}
		else
		{
			int x = r;
			per(k, 15, 0) if(x + (1 << k) < n && qry(l, x + (1 << k)) <= i)
				x += 1 << k;
			ans[++x] = i;
			rep(j, r + 1, x - 1)
				s[++top] = j;
			r = x;
		}
	}
    return ans;
}
