#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int pa[200],qu[200][200],cnt[200],ck=1;
vector<int>res;
queue<int>id;
void init(int c,int t)
{
	if(c==9||c==10)ck=0;
	else if(c>3)ck=-1;
}
vector<int> solve1(int n)
{
	vector<int>p(n);p.clear();
	for(int i=0;i<n;i++)
	{
		p.push_back(query(0,i));
		res.push_back(-1);
	} 
	res[0]=0;
	for(int i=1,j=1;i<n;++i)
	{
		if(p[i]!=p[i-1])
		{
			int val=p[i-1]+1;
			res[i]=p[i-1];
			for(;j<i;++j)
			{
				if(res[j]==-1)res[j]=val++;
				if(val==p[i])break;	
			}	
		}	
	} 
	return res;
}
vector<int> solve2(int n)
{
	int l=0,r=n-1,pos=0;
	for(int i=l;i<=r;i++)res.push_back(-1);
	while(l<=r)
	{
		int mid=l+r>>1;
		if(query(0,mid)>0)pos=mid,r=mid-1;
		else l=mid+1;
	} 
	res[pos]=0;
	int lt=pos,rt=pos,val=1,fx=0,fy=0,dl=0;
	for(int i=1;i<n;++i)
	{
		if(val>i)continue;
		if(dl!=1)fx=query(0,rt);
		if(dl!=-1)fy=query(lt,n-1);
		if(fx>i)
		{
			dl=1;
			int llt=lt;
			for(int j=lt-1;j>=0;--j)
			{
				llt--;
				int x=query(j,rt);
				if(x==i)id.push(j);
				else
				{
					res[j]=i;val=i+1;
					if(val==x)break;
					while(id.size())
					{
						int po=id.front();id.pop();
						res[po]=val++;
						if(val==x)break;
					}
					break;
				}
			}
			lt=llt;
		}
		else if(fy>i)
		{
			dl=-1;
			int rrt=rt; 
			for(int j=rt+1;j<n;++j)
			{
				rrt++;
				int x=query(lt,j);
				if(x==i)id.push(j);
				else
				{
					res[j]=i;val=i+1;
					if(val==x)break;
					while(id.size())
					{
						int po=id.front();id.pop();
						res[po]=val++;
						if(val==x)break;
					}
					break;
				}
			}
			rt=rrt;
		}
	}
	return res;
} 
vector<int> perm(int n)
{
	res.clear();
	if(ck==0)return solve1(n);
	else if(ck==-1)return solve2(n);
	for(int i=1;i<=n;++i)pa[i]=i;
	for(int i=1;i<=n;++i)for(int j=i;j<=n;++j)qu[i][j]=query(i-1,j-1);
	do
	{
		bool ck=1;
		for(int i=1;i<=n;i++)
		{
			for(int j=0;j<=n+1;j++)cnt[j]=0;
			for(int j=i,k=0;j<=n;j++)
			{
				cnt[pa[j]-1]=1;
				while(cnt[k])++k;
				if(k!=qu[i][j]){ck=0;break;}
			}	
			if(!ck)break;
		} 
		if(ck)
		{
			for(int i=1;i<=n;i++)res.push_back(pa[i]-1);
			return res;
		}
	}while(next_permutation(pa+1,pa+1+n));
}
