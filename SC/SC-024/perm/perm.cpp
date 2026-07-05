#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	vector<int>p(n);
	vector<pair<int,int>>nspos;
	int poszero=-1;
	int lstq=n;
	set<int>se;
	for(int i=1;i<n;i++)se.insert(i);
	for(int l=0;l<n-1;l++)
	{
		int x=query(l+1,n-1);
		if(x==lstq)
		{
			nspos.push_back(make_pair(x,l));
		}
		else if(x==0)
		{
			poszero=l;
			break;
		}
		else
		{
			lstq=x;
			p[l]=x;
			se.erase(x);
		}
	}
	if(poszero==-1)
	{
		p[n-1]=0;
	}
	else
	{
		lstq=n;
		for(int r=n-1;r>poszero;r--)
		{
			int x=query(0,r-1);
			if(x==lstq)
			{
				nspos.push_back(make_pair(x,r));
			}
			else
			{
				lstq=x;
				p[r]=x;
				se.erase(x);
			}
		}
	}
	sort(nspos.begin(),nspos.end());
	for(auto x:nspos)
	{
		int res=*se.begin();
		se.erase(res);
		p[x.second]=res;
	}
	return p;
}
// 屮了兄弟，好像签上到了！
// 整个区间查询，依次缩短左端点，知道找到 0，再整区间从右边开缩，信息完整！