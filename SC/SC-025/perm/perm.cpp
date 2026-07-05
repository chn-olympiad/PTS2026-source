#include "perm.h"
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
using namespace std;

void init(int c, int t) {
    return;
}
int pos[100010];
std::vector<int> perm(int n) {
	vector<int>ans;
	ans.resize(n);
	rep(i,0,n-1)pos[i]=-1;
	set<int>q;
	rep(i,0,n-1)q.insert(i);
	rep(i,0,n-1)
	{
		int k=query(i+1,n-1);
		if(q.count(k))
		{
			ans[i]=k;
			q.erase(k);
			pos[k]=i;
			if(!k)
			{
				per(j,n-1,i+1)
				{
					k=query(0,j-1);
					if(q.count(k))
					{
						ans[j]=k;
						q.erase(k);
						pos[k]=j;
					}
				}
				break;
			}
		}
	}
	stack<int>stk;
	int l=pos[0],r=pos[0];
	rep(i,1,n-1)
	{
		if(pos[i]!=-1)
		{
			if(pos[i]<l)
			{
				rep(j,pos[i]+1,l-1)stk.push(j);
				l=pos[i];
			}
			if(pos[i]>r)
			{
				rep(j,r+1,pos[i]-1)stk.push(j);
				r=pos[i];
			}
		}
		else
		{
			ans[stk.top()]=i;
			stk.pop();
		}
	}
	
	return ans;
}
/*

linux上做

这里先写思路

考虑刻画增长过程，如当是，找到0，然后依次向左右找到1，2，3……

如果新找到的数在区间内，则其位置可能不确定。

策略简单，考虑从前往后删，每次返回的值如果变小，则说明这个位置的值确定了。否则说明这个位置的值是某个比当前询问出来的值更大的没有被删除的元素。

如果某次删除之后答案为0，则说明这个位置就是0了。

然后我们反转一下，继续做。

先在windows写个暴力拍一下

*/