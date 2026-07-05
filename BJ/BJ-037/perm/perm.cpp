#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t)
{

}

const int N=30005;

int pre[N], suf[N], a[N], l[N], r[N], q[N];
bool have[N];

vector<int> perm(int n)
{
	memset(pre,0,sizeof(pre));
	memset(suf,0,sizeof(suf));
	memset(a,-1,sizeof(a));
	memset(have,0,sizeof(have));
	pre[n-1]=n;
	int zero=0;
	for(int i=n-2;i>=0;i--)
	{
		pre[i]=query(0,i);
		if(!pre[i])
		{
			zero=i+1;
			break;
		}
	}

	suf[0]=n;
	for(int i=zero;i>=1;i--)
		suf[i]=query(i,n-1);

	int lst=0;
	for(int i=0;i<=n-1;i++)
	{
		if(pre[i]!=lst)
		{
			a[i]=lst, have[lst]=true;
			for(int j=lst;j<pre[i];j++)
				r[j]=i;
		}
		lst=pre[i];
	}

	lst=0;
	for(int i=n-1;i>=0;i--)
	{
		if(suf[i]!=lst)
		{
			for(int j=lst;j<suf[i];j++)
				l[j]=i;
			a[i]=lst, have[lst]=true;
		}
		lst=suf[i];
	}

	int ql=1, qr=0, nowl, nowr;
	bool havefirst=false;
	for(int i=0;i<n;i++)
		if(!have[i])
		{
			if(!havefirst)
			{
				for(int j=l[i];j<=r[i];j++)
					if(a[j]==-1)
						q[++qr]=j;
				nowl=l[i], nowr=r[i];
				havefirst=true;
			}
			else
			{
				for(int j=l[i];j<nowl;j++)
					if(a[j]==-1)
						q[++qr]=j;

				for(int j=nowr+1;j<=r[i];j++)
					if(a[j]==-1)
						q[++qr]=j;
				nowl=l[i], nowr=r[i];
			}
			a[q[ql++]]=i;
		}

	vector<int> ans;
	for(int i=0;i<n;i++)
		ans.push_back(a[i]);
	return ans;
}