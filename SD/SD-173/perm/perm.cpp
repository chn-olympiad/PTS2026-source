#include "perm.h"
#include <vector>
using namespace std;
void init(int c, int t){}
vector <int> perm(int n)
{
	vector <int> ret;
	ret.resize(n);
	int L, R, fl, fr, l = 0, r = n - 1, mid, ans, ansret, getret;
	while (l <= r)
	{
		mid = (l + r) >> 1;
		if (getret = query(0, mid))
		{
			ans = mid;
			r = mid - 1;
		}
		else
		{
			l = mid + 1;
		}
	}
	ret[ans] = 0;
	L = R = fl = fr = ans;
	int nowi = 1;
	while (nowi < n)
	{
		if ((getret = query(0, R)) > nowi)
		{
			l = 0;
			r = L - 1;
			while (l <= r)
			{
				int mid = (l + r) >> 1;
				if ((getret = query(mid, R)) > nowi)
				{
					ans = mid;
					ansret = getret;
					l = mid + 1;
				}
				else
				{
					r = mid - 1;
				}
			}
			ret[L = ans] = nowi;
			for (int i = nowi + 1;i < ansret;i++)
			{
				while (fl > L && ret[--fl]);
				if (fl == L)
				{
					while (fr < R && ret[++fr]);
					ret[fr] = i;
				}
				else
				{
					ret[fl] = i;
				}
			}
			nowi = ansret;
		}
		else
		{
			l = R + 1;
			r = n - 1;
			while (l <= r)
			{
				int mid = (l + r) >> 1;
				if ((getret = query(L, mid)) > nowi)
				{
					ans = mid;
					ansret = getret;
					r = mid - 1;
				}
				else
				{
					l = mid + 1;
				}
			}
			ret[R = ans] = nowi;
			for (int i = nowi + 1;i < ansret;i++)
			{
				while (fr < R && ret[++fr]);
				if (fr == R)
				{
					while (fl > L && ret[--fl]);
					ret[fl] = i;
				}
				else
				{
					ret[fr] = i;
				}
			}
			nowi = ansret;
		}
	}
	return ret;
}
