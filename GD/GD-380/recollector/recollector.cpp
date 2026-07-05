#include<iostream>
#include<cstdio>
#include<vector>
#define int long long
using namespace std;
int g[5010],p1[5010],p2[5010],n,f1[5010],t,lk[5010];
vector<int>f[5010];
vector<pair<int,int>>d[5010],p[5010],kl;
void kill(int q,int w)
{
	for(auto i:f[q])
		if(i!=w)
			kill(i,q);
	for(auto i=f[q].begin();i!=f[q].end();i++)
		if((*i)==w)
		{
			f[q].erase(i);
			return;
		}
}
void hs(int q)
{
	for(auto i:f[q])
		hs(i);
	int e=f[q].size()-1;
	if(e==-1)
	{
		d[q].push_back({1,1});
		return;
	}
	if(e==0)
	{
		for(auto i:d[f[q][0]])
			d[q].push_back({i.first+1,i.second});
		f1[f[q][0]]=1;
		return;
	}
	for(auto i:d[f[q][e]])
		p[f[q][e]].push_back(i);
	for(int i=e-1;i>=0;i--)
	{
		for(auto j:d[f[q][i]])
			for(auto k:p[f[q][i+1]])
				(p1[k.first+j.first]+=j.second*k.second)%=998244353;
		for(int j=1;j<=n;j++)
			if(p1[j]!=0)
			{
				p[f[q][i]].push_back({j,p1[j]});
				p1[j]=0;			
			}
	}
	for(auto i:d[f[q][0]])
		for(auto j:p[f[q][1]])
		{
			int bs=i.second*j.second%998244353*i.first%998244353*g[i.first+j.first];
			(f1[f[q][0]]+=bs)%=998244353;
			(p2[i.first+1]+=bs)%=998244353;			
		}
	for(int i=1;i<e;i++)
	{
		for(auto j:d[f[q][i-1]])
			for(auto k:p[f[q][i+1]])
				(lk[j.first+k.first]+=j.second*k.second)%=998244353;
		kl.clear();
		kl.shrink_to_fit();
		for(int j=1;j<=n;j++)
			if(lk[j]!=0)
			{
				kl.push_back({j,lk[j]});
				lk[j]=0;				
			}
		for(auto j:d[f[q][i]])
		{
			for(auto k:d[f[q][i-1]])
			{
				(p1[k.first+j.first]+=j.second*k.second)%=998244353;
			}
			for(auto k:kl)
			{
				int bs=k.second*j.second%998244353*j.first%998244353*g[j.first+k.first];
				(f1[f[q][i]]+=bs)%=998244353;
				(p2[j.first+1]+=bs)%=998244353;					
			}			
		}
		d[f[q][i]].clear();
		for(int j=1;j<=n;j++)
			if(p1[j]!=0)
			{
				d[f[q][i]].push_back({j,p1[j]});
				p1[j]=0;			
			}		
	}
	for(auto i:d[f[q][e]])
		for(auto j:d[f[q][e-1]])
		{
			int bs=i.second*j.second%998244353*i.first%998244353*g[i.first+j.first];
			(f1[f[q][e]]+=bs)%=998244353;
			(p2[i.first+1]+=bs)%=998244353;
		}	
	for(int i=1;i<=n;i++)
		if(p2[i]!=0)
		{
			d[q].push_back({i,p2[i]});	
			p2[i]=0;		
		}
}
void as(int q,int w)
{
	(t+=w)%=998244353;
	for(auto i:f[q])
		as(i,(w+998244354-f1[i])%998244353);
}
int _pow(int x,int y)
{
	int z=1;
	while(y)
	{
		if(y&1)
			z=z*x%998244353;
		x=x*x%998244353;
		y>>=1;
	}
	return z;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int T,u,o,sb;
	cin>>sb>>T;
	for(int i=1;i<=5000;i++)
		g[i]=_pow(i,998244351);
	while(T--)
	{
		cin>>n;
		for(int i=1;i<=n;i++)
		{
			f[i].clear();
			f1[i]=0;
			p[i].clear();
			p[i].shrink_to_fit();
			d[i].clear();	
			d[i].shrink_to_fit();		
		}
		for(int i=1;i<n;i++)
		{
			cin>>u>>o;
			f[u].push_back(o);
			f[o].push_back(u);
		}
		kill(1,0);
		hs(1);
		t=0;
		as(1,0);
		cout<<t<<'\n';
//		for(auto i:d[1])
//			cout<<i.first<<' '<<i.second<<'\n';
	}
//	while(1);
	return 0;
}
