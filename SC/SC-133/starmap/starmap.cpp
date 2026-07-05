#include "starmap.h"
#include<bits/stdc++.h>
const int X=1e3+5;
int s1[1000005];
void init(int c, int t) {
	for(int i=1;i<=1e6;i++)
	{
		s1[i]=(i&1)+s1[i>>1];
	}
	return;
}
int nq,mq,kq,bj[X];
bool vis[X],b[505][505];
int cnt=0;
void jb(int a,int b,int s,int step,int gs,int xs)
{
	if(step==nq+1)
	{
		if(gs==kq)
		{
			
			//printf("bj[%d]+=%d\n",xs,s);
			bj[xs]+=s;
		}
		return;
	}
	if(step!=a and step!=b)jb(a,b,s,step+1,gs,xs<<1);
	jb(a,b,s,step+1,gs+1,xs<<1|1);
}
int ans[105],dl[X],dlc,ans2[250005];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v)
{
	if(n<=8)
	{
		memset(ans,0,sizeof(ans));
		memset(dl,0,sizeof(dl));
		dlc=0;
		cnt=0;
		memset(vis,0,sizeof(vis));
		memset(b,0,sizeof(b));
		memset(bj,0,sizeof(bj));
		nq=n;
		mq=m;
		kq=k;
		for(int i=0;i<m;i++)
		{
			jb(u[i],v[i],1,1,0,0);
			b[u[i]][v[i]]=b[v[i]][u[i]]=1;
		}
		for(int i=0;i<=(1<<n)-1;i++)
		{
			if(bj[i]*2<k*(k-1)/2 and s1[i]==k)
			{
				dl[++dlc]=i;
				vis[i]=1;
			}
		}
		//return;
		while(dlc)
		{
			int s=dl[dlc--];
			vis[s]=0;
			if(bj[s]*2>=k*(k-1)/2)continue;
			ans[++cnt]=s;
			for(int i=1;i<=n;i++)
			{
				for(int j=i+1;j<=n;j++)
				{
					if((s&(1<<(n-i))) and (s&(1<<(n-j))))
					{
						jb(i,j,(b[i][j]?-1:1),1,0,0);
						b[i][j]^=1;
						b[j][i]^=1;
					}
				}
			}
			for(int i=0;i<=(1<<n)-1;i++)
			{
				if(bj[i]*2<k*(k-1)/2 and !vis[i] and s1[i]==k)
				{
					dl[++dlc]=i;
					vis[i]=1;
				}
			}
		}
		int zans=0;
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				if(b[i][j])zans++;
			}
		}
		report(zans);
		for(int i=1;i<=cnt;i++)
		{
			std::vector<int> v;
			for(int j=0;j<n;j++)
			{
				if(ans[i]&(1<<j))
				{
					v.push_back(n-j);
				}
			}
			invert(v);
		}
	}
	else
	{
		
	}
}