/*
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    query(0, 3);
    query(3, 4);
    query(1, 5);
    query(3, 5);
    return std::vector<int>{4, 2, 5, 3, 0, 1};
}
*/
#include <bits/stdc++.h>
const int N = 3e4+10;
#include "perm.h"
using namespace std;
int C;
int t[N], nxt[N];
void init(int c, int t)
{
	C = c;
}
bool check(int x)
{
	return query(0, x-1) != 0;
}
std::vector<int> perm(int n) {
	memset(nxt,0,sizeof(nxt));
	vector<int> v;
	for(int i=1; i<=n; i++) v.push_back(0);
	if(C<=8||C>=13)
	{
	    int l = 1, r = n;
	    while(l < r)
		{
			int mid = l + r >> 1;
			if(check(mid)) r = mid;
			else l = mid + 1;
		}
		v[l-1] = -1;
		int lll = l;
		for(int t = 1; t < n; t++)
		{
			int ll, rr;
			if(query(l-1, r-1)>t)
			{
				for(int i = l; i < r; i++)
				{
					if(nxt[i]) i = nxt[i];
					if(v[i-1]==0)
					{
						v[i-1] = t;
						nxt[l] = i+1;
						break;
					}
				}
				continue;
			}
			else if(query(0, r-1)>t)
			{
				ll = 1, rr = l-1;
				while(ll<rr)
				{
					int mid = ll + rr + 1 >> 1;
					if(query(mid-1, r-1)>t) ll = mid;
					else rr = mid - 1;
				}
				v[ll-1] = t;
			}
			else
			{
				ll = r+1, rr = n;
				while(ll<rr)
				{
					int mid = ll + rr >> 1;
					if(query(l-1, mid-1)>t) rr = mid;
					else ll = mid + 1;
				}
				v[ll-1] = t;
			}
			l = min(l, ll);
			r = max(r, ll);
		}
		v[lll-1] = 0;		
	}
	else if(C<=10)
	{
		int cnt = 1;
		for(int i=2; i <= n; i++)
		{
			t[i] = query(0, i-1);
			if(t[i]>cnt)
			{
				v[i-1] = cnt;
				int cc = 0;
				for(int j=cnt+1; j<=t[i]-1; j++)
				{
					while(v[i-1-(j-cnt)-cc]) cc++;
					v[i-1-(j-cnt)-cc]=j;
				}
				cnt = t[i];
			}
		}
		int cnt2 = n-1;
		for(int i=n; i>=2; i--)
		{
			if(v[i-1]) continue;
			v[i-1] = cnt2--;
			if(cnt2<cnt) break;
		}
	}
	else
	{
		int l = 1, r = n;
	    while(l < r)
		{
			int mid = l + r >> 1;
			if(check(mid)) r = mid;
			else l = mid + 1;
		}
		int ll = l, rr = l;
		for(int i = 1; i < n; i++)
		{
			if(ll>=2&&query(ll-2, rr-1)>i) v[ll-2] = i, ll--;
			else v[rr] = i, rr++;	
		}
	}
    return v;
}
