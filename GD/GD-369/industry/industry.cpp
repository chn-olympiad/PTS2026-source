#include<bits/stdc++.h>
using namespace std;
long long n,ro=1,m,s,w,C,d[100100],f[100100][20],x,y,o,O,r;
vector<int>a[200100];
int lc(int x,int y)
{
	if(d[x]<d[y])
	{
		swap(x,y);
	}
	for(int i=19;i>=0;i--)
	{
		if(d[f[x][i]]>=d[y])
		{
			x=f[x][i];
		}
	}
	if(x==y)
	{
		return x;
	}
	for(int i=19;i>=0;i--)
	{
		if(f[x][i]!=f[y][i])
		{
			x=f[x][i];
			y=f[y][i];
		} 
	} 
	return f[x][0];
}
void p(int x,int fa)
{
	f[x][0]=fa;
	d[x]=d[fa]+1;
	for(int i=1;i<20;i++)
	{
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for(int v:a[x])
	{
		if(v!=fa)
		{
			p(v,x);
		}
	}
}

long long so(int i)
{
	if(i==ro)
	{
		return (O?w:1);
	}
	if(!O)
	{
		return (y==ro)+(y==i);
	}
	else
	{
		return 1+(y!=x); 
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1;i<n;i++)
	{
		cin>>x>>y;
		a[x].push_back(y);
		a[y].push_back(x);
	}
	for(int i=2;i<=n;i++)
	{
		if(int(a[i].size())>=n-1)
		{
			ro=i;
			break;
		}
	}
	p(ro,0);
	cin>>m;
	for(;m--;)
	{
		cin>>x>>y>>o>>O>>r;
		long long v=lc(x,y);
		w=d[x]+d[y]-2*d[v]+1;
		if(r==1)
		{
			if(o==1&&O==1)
			{
				s=d[x]+d[y]-2*d[v]+1;
			}
			else if(o==0&&O==0)
			{
				s=(x==y);
			}
			else
			{
				s=1;
			}
		}
		else if(C==1)
		{
			if(r>=3)
			{
				
				s=(o?w:1)*(O?w:1);
				//if(x==93072&&y==97658)// 0 1 4
				//	cout<<d[x]<<' '<<d[y]<<' '<<d[v]+1<<"??\n";
			} 
			else
			{
				s=so(x);
				if(o)
				{
					if(x!=y)
					{
						s+=so(y);
					}
					if(x!=ro&&y!=ro)
					{
						s+=so(ro); 
					}
				}
			}
		}
		cout<<s<<"\n";
	}
}
