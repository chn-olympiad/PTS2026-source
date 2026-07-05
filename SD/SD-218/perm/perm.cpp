#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C=0;
void init(int c, int t)
{
	C=c;
    return;
}
vector<int>ans;
set<int>s;
int Pre[30005],Suf[30005];
vector<int> perm(int n)
{
	ans.clear();s.clear();
	for(int i=0;i<n;i++)s.insert(i);
	for(int i=0;i<n;i++)ans.push_back(0);
	Suf[0]=n;
	Pre[n-1]=n;
	int id=0;
	while(1)
	{
		if(id==n-1)break;
		int K=query(id+1,n-1);
		Suf[id+1]=K;
		if(K==0)break;
		id++;
	}
//	cerr<<id<<' ';
	for(int i=id;i<n-1;i++)
		Pre[i]=query(0,i);
	s.erase(id);
	int l=id,r=id;
	for(int i=1;i<n;i++)
	{
		if(Pre[r]>i&&Suf[l]>i)
		{
			int x=(*s.upper_bound(l));
			ans[x]=i;
			s.erase(x);
//			cerr<<x<<' ';
		}
		else if(Pre[r]>i)
		{
			while(1)
			{
				l--;
				if(Suf[l]>i)break;
			}
			ans[l]=i;
			s.erase(l);
//			cerr<<l<<' ';
		}
		else if(Suf[l]>i)
		{
			while(1)
			{
				r++;
				if(Pre[r]>i)break;
			}
			ans[r]=i;
			s.erase(r);
//			cerr<<r<<' ';
		}
	}
	return ans;

}
/*
还剩15分钟了，开始吐槽（ 
感谢出题人给我一道题让我做出来（严肃
鉴定为蓝题 
1h写完，但是真的没有区分度吧，一般只要来参加的我感觉都会，还不如昨天T1
而且就算不会正解85分左右也是平凡的  
等出分看看有没有不会85的 
气笑了，怎么check是n^2的，这辈子有了 
*/ 
