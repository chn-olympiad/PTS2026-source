#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
//int f[110][110];
unordered_map<int,unordered_map<int,int> >f;
int g(int l,int r)
{
	if(f[l][r])return f[l][r];
	f[l][r]=query(l,r);
	
//	cout<<l+1<<" "<<r+1<<"\n";
//	cin>>f[l][r];
	return f[l][r];
}
void init(int c,int t)
{
	return ;
}
//不是，发下来的东西生成的perm根本执行不了
//我怎么测啊,啥反馈都没有 
//ccf你换一种交互方式不行吗，CF那种就行 
vector<int> perm(int n)
{
	vector<int>ans(n);
	f.clear();
//	memset(f,0,sizeof f);
	f[0][n-1]=n;
	if(g(0,0)==1)
	{
		int lst=1;
		queue<int>fre;
		for(int i=1;i<n;i++)
		{
			int now=g(0,i);
			if(now==lst)
			{
				fre.push(i);
			}
			else
			{
				ans[i]=lst;
				for(int j=lst+1;j<now;j++)
				{
					ans[fre.front()]=j;
					fre.pop();
				}
			}
			lst=now;
		}
		
		return ans;
	}
	int l=0,r=n-1,res=-1;
	while(l<=r)
	{
		int mid=(l+r)/2;
		if(g(mid,n-1)!=0)
		{
			res=mid;
			l=mid+1;
		}
		else r=mid-1;
	}
	//找到0的位置
	ans[res]=0;
	int L=res,R=res,nxt=1;
	queue<int>fre;//空闲位置
	while(nxt<n)
	{
		if(g(L,n-1)>nxt)//在右边
		{
			int l=R+1,r=n-1,res=-1;
			while(l<=r)
			{
				int mid=(l+r)/2;
				if(g(L,mid)>nxt)
				{
					res=mid;
					r=mid-1;
				}
				else l=mid+1;
			}
			ans[res]=nxt;
			for(int i=R+1;i<res;i++)fre.push(i);
			int lst=nxt;
			nxt=g(L,res);
			for(int i=lst+1;i<nxt;i++)
			{
				ans[fre.front()]=i;
				fre.pop();
			}
			R=res;
		}
		else
		{
			int l=0,r=L-1,res=-1;
			while(l<=r)
			{
				int mid=(l+r)/2;
				if(g(mid,R)>nxt)
				{
					res=mid;
					l=mid+1;
				}
				else r=mid-1;
			}
			ans[res]=nxt;
			for(int i=res+1;i<L;i++)fre.push(i);
			int lst=nxt;
			nxt=g(res,R);
			for(int i=lst+1;i<nxt;i++)
			{
				ans[fre.front()]=i;
				fre.pop();
			}	
			L=res;	
		}
	}
    return ans;
}
//signed main()
//{
//	
//	int n;cin>>n;
//	auto u=perm(n);
//	for(auto v:u)cout<<v<<" ";
//	
//	return 0;
//}