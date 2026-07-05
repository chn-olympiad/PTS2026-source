#include<bits/extc++.h>
#include "perm.h"
using namespace std;
#define llg long long 

const int N=3e5+5;
int p[N],fx[N],n;
bool vis[N];
queue<int>q;
bool xz_p0,xz_k;
__gnu_pbds::cc_hash_table<llg,int>mp;

inline int get_query(int l,int r)
{
	if(l==0&&r==n-1)
		return n;
	if(mp[1ll*l*(n+1)+r]!=0)
		return mp[1ll*l*(n+1)+r];
	return mp[1ll*l*(n+1)+r]=query(l,r);
}

vector<int>perm(int nnn)
{
	n=nnn;
	for(int i=0;i<=n;i++)
		p[i]=fx[i]=vis[i]=0;
	while(q.empty()==false)
		q.pop();
	mp.clear();
	int ll=-1,rr=n-1;
	if(xz_p0)
		rr=0;
	else
	{
		while(ll+1<rr)
		{
			int mid=(ll+rr)>>1;
			int v=get_query(0,mid);
			if(v>0)
				rr=mid;
			else
				ll=mid;
		}
	}
	int lt=rr,rt=rr;
	for(int i=1;i<n;i++)
	{
		if(vis[i]==true)
			continue;
		if(lt==0)
			fx[i]=2;
		if(rt==n-1)
			fx[i]=1;
		if(fx[i]==0)
		{
			int val=rand()%(lt+(n-1-rt));
			if(val<=lt)
			{
				int w=get_query(0,rt);
				for(int j=i;j<w;j++)
					fx[j]=1;
				fx[w]=2;
			}
			else
			{
				int w=get_query(lt,n-1);
				for(int j=i;j<w;j++)
					fx[j]=2;
				fx[w]=1;
			}
		}
		if(fx[i]==1)
		{
			if(xz_k)
			{
				lt--;
				continue;
			}
			int w=-1;
			while(lt>0&&w<=i)
			{
				w=get_query(--lt,rt);
				if(w<=i)
					q.push(lt);
			}
			p[lt]=i;
			for(int j=i+1;j<w;j++)
				p[q.front()]=j,vis[j]=true,q.pop();
		}
		else
		{
			if(xz_k)
			{
				rt++;
				continue;
			}
			int w=-1;
			while(rt<n-1&&w<=i)
			{
				w=get_query(lt,++rt);
				if(w<=i)
					q.push(rt);
			}
			p[rt]=i;
			for(int j=i+1;j<w;j++)
				p[q.front()]=j,vis[j]=true,q.pop();
		}
	}
	vector<int>ans;
	for(int i=0;i<n;i++)
		ans.push_back(p[i]);//,cerr<<p[i]<<" ";
	// cerr<<"\n";
	return ans;
}

void init(int c,int t)
{
	srand(time(0)^clock());
	if(c==9||c==10)
		xz_p0=true;
	else if(c==11||c==12)
		xz_k=true;
	return ;
}