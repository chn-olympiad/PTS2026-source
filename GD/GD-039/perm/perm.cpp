#include "perm.h"
#include<iostream>
#include<cstdio>
#include<queue>
using namespace std;

void init(int c, int t)
{
    return;
}

std::vector<int> perm(int n)
{
	vector<int> a(n, -1);
	queue<int> pos;
	while(!pos.empty()) pos.pop(); 
	 
	int nl = 0, nr = n - 1;
	while(nl < nr)
	{
		int mid = nl + nr >> 1;
		if(query(nl, mid) > 0) nr = mid;
		else nl = mid + 1;
	}
	a[nl] = 0;
	
	for(int i = 1; i < n; )
	{
		int l = 0, r = n - 1;
		while(l < r)
		{
			if(r == nr) r = nl - 1;
			if(l == nl) l = nr + 1;
			int len = r - l + 1;
			if(l < nl && nr < r) len -= (nr - nl + 1);
			int mid = l + (len >> 1) - 1;
			if(l < nl && nl <= mid) mid += (nr - nl + 1);
			
			if(nr < mid)
			{
				if(query(min(l, nl), mid) > i) r = mid;
				else l = mid + 1;
			}
			else if(mid < nl)
			{
				if(query(mid + 1, max(r, nr)) > i) l = mid + 1;
				else r = mid;
			}
		}
		a[l] = i;
		for(int j = nl - 1; j > l; j--) pos.push(j);
		nl = min(nl, l);
		for(int j = nr + 1; j < r; j++) pos.push(j);
		nr = max(nr, r);
		i++;
		
		int tmp = query(nl, nr);
		while(i < tmp)
		{
			a[pos.front()] = i;
			pos.pop();
			i++;
		}
	}
	
    return a;
}
