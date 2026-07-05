#include <bits/stdc++.h>
using namespace std;
struct F
{
	int to[200012],ns[200012],fs[200012],m=0;
	void adds(int f,int t)
	{
		m++;
		to[m]=t;
		ns[m]=fs[f];
		fs[f]=m;
	}
	void add(int f,int t)
	{
		adds(f,t);
		adds(t,f);
	}
};
F f;
struct S
{
	int x;
	int g;
	int s;
	int h;
};
S z[6012];
int b[6012][6012];
priority_queue<int,vector<int>,greater<int> > p3;
int t[6012];
int d[100012];
bool cmp1(S x,S y)
{
	return x.s<y.s;
}
char cmp2(int x,int y)
{
	priority_queue<int,vector<int>,greater<int> > p1,p2;
	int ii=f.fs[z[x].x];
	while(ii)
	{
		if(f.to[ii]!=z[x].g) p1.push(z[b[f.to[ii]][z[x].x]].h);
		ii=f.ns[ii];
	}
	ii=f.fs[z[y].x];
	while(ii)
	{
		if(f.to[ii]!=z[y].g) p2.push(z[b[f.to[ii]][z[y].x]].h);
		ii=f.ns[ii];
	}
	while(!p1.empty()&&!p2.empty())
	{
		if(p1.top()<p2.top()) return '>';
		if(p1.top()>p2.top()) return '<';
		p1.pop();
		p2.pop();
	}
	if(!p1.empty()) return '>';
	if(!p2.empty()) return '<';
	return '=';
}
int dfs1(int x,int g)
{
	int s=1;
	int ii=f.fs[x];
	while(ii)
	{
		if(f.to[ii]!=g) s+=dfs1(f.to[ii],x);
		ii=f.ns[ii];
	}
	return s;
}
int dfs2(int x,int g,int e)
{
	p3.push(z[b[x][g]].h);
	int ii=f.fs[x];
	int w=0;
	while(ii)
	{
		if(f.to[ii]!=g) w=max(w,dfs2(f.to[ii],x,e));
		ii=f.ns[ii];
	}
	if(x==e) return b[x][g];
	return w;
}
int judge(int s,int t,int r,int o)
{
	if(s==o)
	{
		if(t==o) return 1;
		if(t!=o&&r!=1) return 1;
		return 0;
	}
	if(s!=o)
	{
		if(t==s) return 1;
		if(t==o&&r!=1) return 1;
		if(t!=o&&t!=s&&r>=3) return 1;
		return 0;
	}
	return 0;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int C,n,m,o=0;
	cin>>C>>n;
	for(int i=1;i<=n-1;i++)
	{
		int x,y;
		cin>>x>>y;
		f.add(x,y);
		d[x]++;
		d[y]++;
	}
	for(int i=1;i<=n;i++)
		if(d[i]==n-1) o=i;
	cin>>m;
	if(o)
	{
		while(m--)
		{
			int s,t,ox,oy,r,d=0;
			cin>>s>>t>>ox>>oy>>r;
			if(s==t)
			{
				ox=0;
				oy=0;
			}
			if(ox==0&&oy==0) d+=judge(s,t,r,o);
			if(ox==0&&oy==1)
			{
				d+=judge(s,s,r,o);
				d+=judge(s,t,r,o);
				if(s!=o&&t!=o) d+=judge(s,o,r,o);
			}
			if(ox==1&&oy==0)
			{
				d+=judge(s,t,r,o);
				d+=judge(t,t,r,o);
				if(s!=o&&t!=o) d+=judge(o,t,r,o);
			}
			if(ox==1&&oy==1)
			{
				d+=judge(s,s,r,o);
				d+=judge(s,t,r,o);
				d+=judge(s,t,r,o);
				d+=judge(t,t,r,o);
				if(s!=o&&t!=o)
				{
					d+=judge(o,s,r,o);
					d+=judge(o,t,r,o);
					d+=judge(o,o,r,o);
					d+=judge(s,o,r,o);
					d+=judge(t,o,r,o);
				}
			}
			cout<<d<<endl;
		}
		return 0;
	}
	int sc=0;
	for(int i=1;i<=n;i++)
	{
		int ii=f.fs[i];
		while(ii)
		{
			sc++;
			z[sc]=(S){i,f.to[ii],0,1};
			ii=f.ns[ii];
		}
	}
	for(int i=1;i<=n;i++)
	{
		sc++;
		z[sc]=(S){i,0,0,1};
	}
	for(int i=1;i<=sc;i++)
		z[i].s=dfs1(z[i].x,z[i].g);
	sort(z+1,z+sc+1,cmp1);
	for(int i=1;i<=sc;i++)
		b[z[i].x][z[i].g]=i;
	for(int i=1;i<=sc;i++)
	{
		memset(t,0,sizeof t);
		for(int j=1;j<=i-1;j++)
		{
			char r=cmp2(i,j);
			if(r=='>') t[j]++;
			if(r=='<') t[i]++;
		}
		for(int j=1;j<=i;j++)
			z[j].h+=t[j];
	}
	while(m--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		while(!p3.empty()) p3.pop();
		int c=dfs2(s,0,t),d=1;
		p3.push(10000000);
		while(p3.top()<z[c].h)
		{
			d++;
			p3.pop();
		}
		if(d<=r) cout<<1<<endl;
		if(d>r) cout<<0<<endl;
	}
	return 0;
}
// 09:10 - 10:40, 16 points
// 11:40 - 11:50, 20 points

