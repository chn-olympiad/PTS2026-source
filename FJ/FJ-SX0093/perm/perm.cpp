#include <bits/stdc++.h>
#include "perm.h"

std::vector<int> perm(int n) 
{
	int f=1,cnt=0;
	std::vector<int> ans(n),s(n);
	for(int i=0;i<n;i++)ans[i]=-1;
	ans[0]=0;
	s[0]=1;
	for(int i=1;i<n;i++)
	{
		int p=query(0,i);
		if(p>=f+1)
		{
			s[f]=1;
			ans[i]=f;
			f=p;
		}
	}
	for(int i=0;i<n;i++)
	{
		if(!s[i])
		{
			while(ans[cnt]!=-1)cnt++;
			ans[cnt]=i;
		}
	}
    return ans;
}
void init(int c, int t) {
    return;
}
