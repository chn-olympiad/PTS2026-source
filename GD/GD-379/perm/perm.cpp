#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int csd,q,f[20][20],f1[300010],p[300010],la[300010],ne[300010];
bool b[20];
void init(int c,int t)
{
	q=t;
	csd=c;
	return;
}
vector<int> perm(int n)
{
	if(csd>=1 && csd<=3)
	{
		for(int i=0;i<n;i++)
		{
			for(int j=i;j<n;j++)
			{
				f[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++) p[i]=i;
		do
		{
			bool ft=true;
			for(int i=0;i<n;i++)
			{
				int x=0;
				for(int j=0;j<=n;j++)
				{
					b[j]=false;
				}
				for(int j=i;j<n;j++)
				{
					b[p[j]]=true;
					while(x<n && b[x]) x++;
					if(f[i][j]!=x) ft=false;
				}
			}
			if(ft)
			{
				vector<int> ans;
				for(int i=0;i<n;i++) ans.push_back(p[i]);
				return ans;
			}
		}while(next_permutation(p,p+n));
	}
	if(csd>=9 && csd<=10)
	{
		int x=1,num=1;
		p[0]=0;
		f1[0]=1;
		for(int i=0;i<=n;i++) p[i]=0;
		for(int i=1;i<n;i++)
		{
			f1[i]=query(0,i);
			if(f1[i]!=f1[i-1])
			{
				p[i]=f1[i-1];
				num=f1[i-1]+1;
				for(int j=x;j<i && num<f1[i];j++)
				{
					if(p[j]==0)
					{
						p[j]=num;
						num++;
					}
				}
			}
		}
		for(int j=x;j<n && num<n;j++)
		{
			if(p[j]==0)
			{
				p[j]=num;
				num++;
			}
		}
		vector<int> ans;
		for(int i=0;i<n;i++) ans.push_back(p[i]);
		return ans;
	}
	if(csd>=11 && csd<=12)
	{
		if(query(0,0)==1)
		{
			int x=1,num=1;
			p[0]=0;
			f1[0]=1;
			for(int i=0;i<=n;i++) p[i]=0;
			for(int i=1;i<n;i++)
			{
				f1[i]=query(0,i);
				if(f1[i]!=f1[i-1])
				{
					p[i]=f1[i-1];
					num=f1[i-1]+1;
					for(int j=x;j<i && num<f1[i];j++)
					{
						if(p[j]==0)
						{
							p[j]=num;
							num++;
						}
					}
				}
			}
			for(int j=x;j<n && num<n;j++)
			{
				if(p[j]==0)
				{
					p[j]=num;
					num++;
				}
			}
			vector<int> ans;
			for(int i=0;i<n;i++) ans.push_back(p[i]);
			return ans;
		}
		else
		{
			int x=1,num=1;
			p[0]=0;
			f1[0]=1;
			for(int i=0;i<=n;i++) p[i]=0;
			for(int i=1;i<n;i++)
			{
				f1[i]=query(n-i-1,n-1);
				if(f1[i]!=f1[i-1])
				{
					p[i]=f1[i-1];
					num=f1[i-1]+1;
					for(int j=x;j<i && num<f1[i];j++)
					{
						if(p[j]==0)
						{
							p[j]=num;
							num++;
						}
					}
				}
			}
			for(int j=x;j<n && num<n;j++)
			{
				if(p[j]==0)
				{
					p[j]=num;
					num++;
				}
			}
			vector<int> ans;
			for(int i=n-1;i>=0;i--) ans.push_back(p[i]);
			return ans;
		}
	}
	for(int i=0;i<=n;i++)
	{
		p[i]=0;
		ne[i]=i+1;
		la[i]=i-1;
	}
	la[0]=0;
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r)/2;
		if(query(l,mid)>0) r=mid;
		else l=mid+1;
	}
	la[ne[l]]=la[l];
	ne[la[l]]=ne[l];
	for(int i=1;i<n;i++)
	{
		if(query(0,r)>i)
		{
			int ll=0,rr=l-1;
			while(ll<rr)
			{
				int mid=(ll+rr+1)/2;
				if(query(mid,r)>i) ll=mid;
				else rr=mid-1;
			}
			l=ll;
			p[ll]=i;
			la[ne[ll]]=la[ll];
			ne[la[ll]]=ne[ll];
			int x=query(ll,r)-1,y=ll;
			while(i<x)
			{
				i++;
				y=ne[y];
				la[ne[y]]=la[y];
				ne[la[y]]=ne[y];
				p[y]=i;
			}
		}
		else
		{
			int ll=r+1,rr=n-1;
			while(ll<rr)
			{
				int mid=(ll+rr)/2;
				if(query(l,mid)>i) rr=mid;
				else ll=mid+1;
			}
			r=rr;
			p[rr]=i;
			la[ne[rr]]=la[rr];
			ne[la[rr]]=ne[rr];
			int x=query(l,rr)-1,y=rr;
			while(i<x)
			{
				i++;
				y=la[y];
				la[ne[y]]=la[y];
				ne[la[y]]=ne[y];
				p[y]=i;
			}
		}
	}
	vector<int> ans;
	for(int i=0;i<n;i++) ans.push_back(p[i]);
	return ans;
}
