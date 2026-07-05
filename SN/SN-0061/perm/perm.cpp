//tieyizhong tangyveyang SN-0061 28103124
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int csd , css;
bool cx[30005];
vector <int> ans;
vector <pair <int , int> > sy;
void init (int c , int t)
{
	csd = c;
	css = t;
}
vector <int> perm (int n)
{
	memset (cx , 0 , sizeof (cx));
	ans.clear ();
	sy.clear (); 
	for (int i = 1;i <= n;i ++) ans.push_back (- 1);
	int lst = 1e9 , r;
	for (r = n - 2;r >= 0;r --)
	{
		int t = query (0 , r);
		if (t < lst) ans[r + 1] = t , cx[t] = 1;
		else ans[r + 1] = - t;
		lst = t;
		if (t == 0) break;
		if (r == 0) ans[0] = 0 , cx[0] = 1;
	}
	lst = 1e9;
	for (int i = 1;i <= r + 1;i ++)
	{
		int t = query (i , n - 1);
		if (t < lst) ans[i - 1] = t , cx[t] = 1;
		else ans[i - 1] = - t;
		lst = t;
	}
	for (int i = 0;i < n;i ++)
		if (ans[i] < 0) sy.push_back ({- ans[i] , i});
	sort (sy.begin () , sy.end ());
	int t = 0;
	for (int i = 0;i < n;i ++)
		if (! cx[i])
		{
			ans[sy[t].second] = i;
			t ++;
		}
	return ans;
}
