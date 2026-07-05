#include <bits/stdc++.h>

#include "perm.h"

void init(int c, int t)
{
	return;
}

std::vector<int> perm(int n)
{
	std::vector<int> ans(n);
	
	for (int i = 0; i < n; ++ i)
	{
		ans[i] = -1;
	}
	
	/*
	binary search
	to find the position of 0
	*/
	auto find_zero = [&]() -> int
	{
		int l = 0, r = n - 1, mid = (l + r) >> 1;
		int ans = -1;
		
		for (; l <= r; mid = (l + r) >> 1)
		{
			if (1 <= query(0, mid))
			{
				ans = mid, r = mid - 1;
			}
			else
			{
				l = mid + 1;
			}
		}
		
		return ans;
	};
	
	/*
	the range at first
	only includes 0
	*/
	int nowl = -1, nowr = -1;
	nowl = nowr = find_zero();
	ans[nowl] = 0;
	
	/*
	find the position of every number
	from 1 to n - 1
	*/
	for (int num = 1; num < n; ++ num)
	{
		/*
		the number is in the range
		*/
		if (num < query(nowl, nowr))
		{
			/*
			find an empty position
			to put the number
			*/
			for (int i = nowl; i <= nowr; ++ i)
			{
				if (ans[i] == -1)
				{
					ans[i] = num;
					break;
				}
			}
			
			continue;
		}
		
		/*
		the number is in the left part
		*/
		if (num < query(0, nowr))
		{
			int l = 0, r = nowl - 1, mid = (l + r) >> 1;
			int pos = -1;
			
			for (; l <= r; mid = (l + r) >> 1)
			{
				if (num < query(mid, nowr))
				{
					pos = mid, l = mid + 1;
				}
				else
				{
					r = mid - 1;
				}
			}
			
			nowl = pos;
			ans[pos] = num;
		}
		
		/*
		the number is in the right part
		*/
		else
		{
			int l = nowr + 1, r = n - 1, mid = (l + r) >> 1;
			int pos = -1;
			
			for (; l <= r; mid = (l + r) >> 1)
			{
				if (num < query(nowl, mid))
				{
					pos = mid, r = mid - 1;
				}
				else
				{
					l = mid + 1;
				}
			}
			
			nowr = pos;
			ans[pos] = num;
		}
	}
	
	return ans;
}
