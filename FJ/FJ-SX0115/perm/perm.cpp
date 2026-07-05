#include"perm.h"
#include<iostream>
#include<algorithm>
using namespace std;
void init(int c,int t)
{
	return;
}
vector<int> perm(int n)
{
	int b[30006];
	int sit[30006];
	vector<int> q(n);
	/*q[0]=query(1,n-1);
	q[n-1]=query(0,n-2);
	b[q[0]]=1;b[q[n-1]]=1;sit[0]=1;sit[n-1]=1;*/
	int l=0,r=n-2;
	while(l<=r)
	{
		int num=query(l,r);
		if(b[num]!=1)
		{
			q[r+1]=num;
			b[num]=1;
			sit[r+1]=1;
		}
		if(num==0)
		{
			break;
		}
		r--;
	}
	l=1,r=n-1;
	while(l<=r)
	{
		int num=query(l,r);
		if(b[num]!=1)
		{
			q[l-1]=num;
			b[num]=1;
			sit[l-1]=1;
		}
		if(num==0)
		{
			break;
		}
		l++;
	}
	int lcb=0;
	for(int i=0;i<=n-1;i++)
	{
		if(b[i]!=1&&lcb==0)
		{
			lcb=i;
			break;
		}
	}
	if(lcb==0)
	{
		for(int i=0;i<=n;i++)
	{
		b[i]=0;
		sit[i]=0;
	}
		return q;
	}
	int min_n=300006,max_n=0;
	for(int i=0;i<=n-1;i++)
	{
		if(q[i]<=lcb-1&&sit[i]==1)
		{
			min_n=min(min_n,i);
			max_n=max(max_n,i);
		}
	}
	int llr=query(min_n,max_n);
	int kfc=llr;
	for(int i=min_n+1;i<=max_n-1;i++)
	{
		if(llr<=lcb)
		{
			break;
		}
		else
		{
			if(sit[i]!=1)
			{
				q[i]=llr-1;
				sit[i]=1;
				b[llr-1]=1;
				llr--;
			}
		}
	}
	while(1)
	{
		if(b[kfc]!=1||kfc==n-1||kfc==0)
		{
			break;
		}
		for(int i=0;i<=n-1;i++)
		{
			if(q[i]==kfc&&sit[i]==1)
			{
				min_n=min(min_n,i);
				max_n=max(max_n,i);
			}
		}
		llr=query(min_n,max_n);
		int ioio=llr;
		for(int i=min_n+1;i<=max_n-1;i++)
		{
			if(llr<=kfc)
			{
				break;
			}
			else
			{
				if(sit[i]!=1&&b[llr-1]!=1)
				{
					q[i]=llr-1;
					sit[i]=1;
					b[llr-1]=1;
					llr--;
				}
			}
		}
		kfc=ioio;
	}
	/*cnt=0;
	for(int i=0;i<=n-1;i++)
	{
		if(b[i]!=1)
		{
			cnt++;
			cqs[cnt]=i;
		}
	}
	for(int i=1;i<=cnt;i++)
	{
		cout<<cqs[i]<<" ";
	}
	cnt=0;
	for(int i=0;i<=n-1;i++)
	{
		if(sit[i]!=1)
		{
			cnt++;
			q[i]=cqs[cnt];
		}
	}*/
	for(int i=0;i<=n;i++)
	{
		b[i]=0;
		sit[i]=0;
	}
	return q;
}
