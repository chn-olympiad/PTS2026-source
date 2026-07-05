/****************************
I hope to get 100pts, if the judging is good for my code. 
Asking times:
badest: n log n
best: 2 log n
But I think I only can get 70pts.
RP++!!! 
I wonder whether I should write 'freopen'.
*****************************/
#include "perm.h"
#include <bits/stdc++.h>
#define mid ((l + r) >> 1)
using namespace std;
int lef, rig, l, r, ans;
void init(int c, int t)
{
    return;
}
vector<int> perm(int n)
{
	queue <long long> q;
	vector <int> f(n, -1);
	lef = rig = l = r = ans = 0;
	//Firstly, search for '0'.
	l = 0, r = n - 1;
	while(l < r)
	{
		if (query(l, mid) > 0)
			r = mid;
		else
			l = mid + 1;
	}
	f[l] = 0;
	lef = rig = l;
	//Secondly, search for other numbers in order, and get the imformation of other bigger numbers to make the times lower.
    for (int i = 1; i < n; i++)
    {
    	for (; i < ans; i++)
    	{
    		f[q.front()] = i;
    		q.pop();
		}
		if (i >= n)
			break;
    	if (rig == n - 1 || query(lef, n - 1) == i)
		{
			l = 0, r = lef - 1;
			while(l < r)
			{
				if (query(((l + r + 1) >> 1), rig) == i)
					r = ((l + r + 1) >> 1) - 1;
				else
					l = ((l + r + 1) >> 1);
			}
			for (long long ii = l + 1; ii < lef; ii++)
				q.push(ii);
			lef = l;
			f[l] = i;
		}
		else
		{
			l = rig + 1, r = n - 1;
			while(l < r)
			{
				if (query(lef, mid) > i)
					r = mid;
				else
					l = mid + 1;
			}
			for (long long ii = rig + 1; ii < l; ii++)
				q.push(ii);
			rig = l;
			f[l] = i;
		}
		ans = query(lef, rig);
	}
    return f;
}
