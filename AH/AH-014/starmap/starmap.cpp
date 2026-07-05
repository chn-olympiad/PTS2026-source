#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;

int C;
int N;

void invert(vector<int> s);

void init(int c, int t)
{
	C=c;
    return;
}
bitset<501> a[501];
bitset<501> re;

void work(vector<int> s)
{
	re.reset();
	for(int i=0;i<s.size();i++) re.set(s[i],1);
	for(int i=0;i<s.size();i++) a[s[i]]^=re;
}

int coun(int t,int y)
{
	int u=0;
	for(int i=y;i<=N;i++) u+=a[t][i];
	if(y<=t&&a[t][t]) u--;
	return u;
}

int final_count()
{
	int ans=0;
	for(int i=1;i<=N;i++)
	{
		ans+=a[i].count();
		ans-=a[i][i];
	}
	ans/=2;
	return ans;
}

vector<int> l;
vector<vector<int> > df;

void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v)
{
	N=n;
	for(int i=1;i<=n;i++) a[i].reset();
	df.clear();
	if(k==2)
	{
		for(int i=0;i<m;i++)
		{
			a[u[i]].set(v[i],1);
			a[v[i]].set(u[i],1);
		}
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
		{
			for(int j=i+1;j<=n;j++)
			{
				if(a[i][j]==0)
				{
					vector<int> u;
					u.push_back(i);
					u.push_back(j);
					invert(u);
					work(u);
				}
			}
		}
		return;
	}
	for(int i=0;i<m;i++)
	{
		a[u[i]].set(v[i],1);
		a[v[i]].set(u[i],1);
	}
	for(int i=1;i<=n-k;i++)
	{
		//cerr<<i<<endl;
		int d=coun(i,i+1);
		//cerr<<d<<endl;
		while(d+k-1<=n-i)
		{
			if(k%2==0&&(n-i-d)%2==0&&d+2*(k-1)>n-i) break;
			l.clear();
			l.push_back(i);
			for(int j=i+1;j<=n;j++)
			{
				if(a[i][j]==0) l.push_back(j);
				if(l.size()==k) break;
			}
			df.push_back(l);
			work(l);
			d=coun(i,i+1);
		}
		//cerr<<"while"<<i<<endl;
		int u=n-i-d;
		if(u%2&&k%2==0)
		{
			l.clear();
			l.push_back(i);
			for(int j=i+1;j<=n;j++)
			{
				if(a[i][j]==0) l.push_back(j);
				if(l.size()==k) break;
			}
			for(int j=i+1;j<=n;j++)
			{
				if(a[i][j]==1) l.push_back(j);
				if(l.size()==k) break;
			}
			df.push_back(l);
			work(l);
			u=n-i-coun(i,i+1);
		}
		//cerr<<coun(i)<<' '<<u<<endl;
		for(int j=1;j<=u/2;j++)
		{
			int x1=0,x2=0;
			for(int o=i+1;o<=n;o++)
			{
				if(a[i][o]==0)
				{
					if(x1==0) x1=o;
					else x2=o;
					if(x1&&x2) break;
				}
			}
			//cerr<<x1<<' '<<x2<<endl;
			l.clear();
			l.push_back(x1);
			l.push_back(i);
			for(int o=i+1;o<=n;o++)
			{
				if(o!=x1&&o!=x2&&o!=i)
				{
					l.push_back(o);
					if(l.size()==k) break;
				}
			}
			df.push_back(l);
			l[0]=x2;
			df.push_back(l);
			a[i].set(x1,1);
			a[i].set(x2,1);
			a[x2].set(i,1);
			a[x1].set(i,1);
		}
	}
	l.clear();
	for(int i=n-k+1;i<=n;i++) l.push_back(i);
	int du=final_count();
	work(l);
	int du1=final_count();
	if(du1>du)
	{
		du=du1;
		df.push_back(l);
	}
	//for(int i=1;i<=n;i++) cout<<i<<' '<<coun(i)<<endl;
	report(du);
	if(df.size()<=p)
	{
		for(int i=0;i<df.size();i++)
		{
			//for(int j=0;j<k;j++) cout<<df[i][j]<<' ';
			//cout<<endl;
			invert(df[i]);
		}
	}
	/*
    if(k%2==0) report(n*(n-1)/2);
    else
    {
		int d0,d1;
		if(n%2==0)
		{
			d1=n-1;
			d0=n-2;
		}
		else
		{
			d0=n-1;
			d1=n-2;
		}
		int cnt=0;
		for(int i=1;i<=n;i++)
		{
			if(to[i].size()%2) cnt+=d1;
			else cnt+=d0;
		}
		report(cnt/2);
	}
	*/
}
