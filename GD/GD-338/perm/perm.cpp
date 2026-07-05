#include "perm.h"
#include<stack>
using namespace std;

void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{
	vector<int> ans(n,-1);
	stack<int> sta;
	int l = 0,r = n-1;
	while(l <= r)
	{
		int mid = (l+r)/2;
		if(query(0,mid) == 0) l = mid+1;
		else r = mid-1;
	}
	ans[l] = 0;
	int st = l,ed = l;
	for(int i = 1; i < n; i++)
	{
//		cout << i << endl;
		int res = query(st,ed);
		if(res > i)
		{
			while(i < res)
			{
				ans[sta.top()] = i;
				sta.pop();
				i++;
			}
			i--;
		}
		else
		{
			if(query(st,n-1) == i)
			{
				int l = 0,r = st-1;
				while(l <= r)
				{
					int mid = (l+r)/2;
					if(query(mid,ed) == i) r = mid-1;
					else l = mid+1;
				}
				ans[r] = i;
				for(int j = r+1; j < st; j++) sta.push(j);
				st = r;
			}
			else
			{
				int l = ed+1,r = n-1;
				while(l <= r)
				{
					int mid = (l+r)/2;
					if(query(st,mid) == i) l = mid+1;
					else r = mid-1;
				}
				ans[l] = i;
				for(int j = ed+1; j < l; j++) sta.push(j);
				ed = l;
			}
		}
	}
	return ans;
}
