#include <bits/stdc++.h>
using namespace std;
const int P=998244353;
int v[10012];
int divs(int a,int b,int p)
{
	if(b%a==0) return b/a;
	long long x=divs(p%a,a-b%a,a);
	return (x*p+b)/a;
}
struct F
{
	int to[10012],ns[10012],fs[10012],m;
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
F f123456[1];
#define f f123456[0]
int h[5012];
struct B
{
	int y;
	int z;
	int a[5012];
};
B b[10012];
void copy(int x,int y)
{
	b[y].z=b[x].z;
	b[y].y=b[x].y;
	for(int i=b[x].y;i<=b[x].z;i++)
		b[y].a[i]=b[x].a[i];
}
void add(int x,int y,int z)
{
	b[z].z=b[x].z+b[y].z;
	b[z].y=b[x].y+b[y].y;
	for(int i=b[z].y;i<=b[z].z;i++)
		b[z].a[i]=0;
	vector<int> v1,v2;
	for(int i=b[x].y;i<=b[x].z;i++)
		if(b[x].a[i]) v1.push_back(i);
	for(int i=b[y].y;i<=b[y].z;i++)
		if(b[y].a[i]) v2.push_back(i);
	for(vector<int>::iterator s1=v1.begin();s1!=v1.end();s1++)
		for(vector<int>::iterator s2=v2.begin();s2!=v2.end();s2++)
		{
			b[z].a[(*s1)+(*s2)]+=1ll*b[x].a[(*s1)]*b[y].a[(*s2)]%P;
			if(b[z].a[(*s1)+(*s2)]>=P) b[z].a[(*s1)+(*s2)]-=P;
		}
}
/*
void another_add(int x,int y,int z)
{
	b[z].z=b[y].z;
	for(int i=0;i<=b[y].z;i++)
		b[z].a[i]=0;
	for(int i=0;i<=b[x].z;i++)
		for(int j=0;j<=b[y].z;j++)
		{
			b[z].a[j]+=1ll*b[x].a[i]*b[y].a[j]%P*v[i+j]%P;
			if(b[z].a[j]>=P) b[z].a[j]-=P;
		}
}
*/
void dfs1(int x,int g)
{
	int ii=f.fs[x];
	while(ii)
	{
		if(f.to[ii]!=g) dfs1(f.to[ii],x);
		ii=f.ns[ii];
	}
	/*
	int q=1;
	copy(10002,10003);
	ii=f.fs[x];
	stack<int> s;
	while(ii)
	{
		if(f.to[ii]!=g)
		{
			s.push(f.to[ii]);
			q+=b[f.to[ii]].z;
			copy(f.to[ii],10004);
			for(int i=0;i<=b[10004].z;i++)
				b[10004].a[i]=1ll*b[10004].a[i]*i%P;
			another_add(10003,10004,f.to[ii]+5000);
			add(10003,f.to[ii],10005);
			copy(10005,10003);
			cout<<x<<" -> "<<f.to[ii]<<" - "<<b[10003].z<<": ";
			for(int j=0;j<=b[10003].z;j++)
				cout<<b[10003].a[j]<<' ';
			cout<<endl;
			cout<<x<<" -> "<<f.to[ii]+5000<<" - "<<b[f.to[ii]+5000].z<<": ";
			for(int j=0;j<=b[f.to[ii]+5000].z;j++)
				cout<<b[f.to[ii]+5000].a[j]<<' ';
			cout<<endl;
		}
		ii=f.ns[ii];
	}
	if(q==1)
	{
		copy(10001,x);
		return;
	}
	b[x].z=q;
	for(int i=0;i<=q;i++)
		b[x].a[i]=0;
	int o=1;
	while(!s.empty())
	{
		int u=s.top();
		s.pop();
		int v=0;
		for(int i=0;i<=b[u+5000].z;i++)
		{
			v+=b[u+5000].a[i];
			if(v>=P) v-=P;
			b[u+5000].a[i]=1ll*b[u+5000].a[i]*o%P;
			b[x].a[i+1]+=b[u+5000].a[i];
			if(b[x].a[i+1]>=P) b[x].a[i+1]-=P;
		}
		h[u]=P+1-1ll*v*o%P;
		if(h[u]>=P) h[u]-=P;
		o=1ll*(P+1-v)*o%P;
	}
	*/
	int q=1;
	copy(10002,10003);
	ii=f.fs[x];
	stack<int> s;
	while(ii)
	{
		if(f.to[ii]!=g)
		{
			s.push(f.to[ii]);
			q+=b[f.to[ii]].z;
			copy(10003,f.to[ii]+5000);
			add(10003,f.to[ii],10004);
			copy(10004,10003);
		}
		ii=f.ns[ii];
	}
	if(q==1)
	{
		copy(10001,x);
		return;
	}
	b[x].z=q;
	b[x].y=0;
	for(int i=0;i<=q;i++)
		b[x].a[i]=0;
	copy(10002,10003);
	while(!s.empty())
	{
		int u=s.top();
		s.pop();
		add(10003,u+5000,10005);
		vector<int> v1,v2;
		for(int i=b[10005].y;i<=b[10005].z;i++)
			if(b[10005].a[i]) v1.push_back(i);
		for(int i=b[u].y;i<=b[u].z;i++)
			if(b[u].a[i]) v2.push_back(i);
		for(vector<int>::iterator s1=v1.begin();s1!=v1.end();s1++)
			for(vector<int>::iterator s2=v2.begin();s2!=v2.end();s2++)
			{
				b[x].a[(*s2)+1]+=1ll*(*s2)*v[(*s1)+(*s2)]%P*b[10005].a[(*s1)]%P*b[u].a[(*s2)]%P;
				h[u]+=1ll*(*s2)*v[(*s1)+(*s2)]%P*b[10005].a[(*s1)]%P*b[u].a[(*s2)]%P;
				if(b[x].a[(*s2)+1]>=P) b[x].a[(*s2)+1]-=P;
				if(h[u]>=P) h[u]-=P;
			}
		add(10003,u,10004);
		copy(10004,10003);
	}
	while(b[x].a[b[x].y]==0&&b[x].y<b[x].z) b[x].y++;
}
int dfs2(int x,int g,int e)
{
	e+=P+1-h[x];
	while(e>=P) e-=P;
	int ii=f.fs[x];
	int ans=e;
	while(ii)
	{
		if(f.to[ii]!=g)
		{
			ans+=dfs2(f.to[ii],x,e);
			if(ans>=P) ans-=P;
		}
		ii=f.ns[ii];
	}
	return ans;
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	for(int i=1;i<=10000;i++)
		v[i]=divs(i,1,P);
	b[10001].y=1;
	b[10001].z=1;
	b[10001].a[1]=1;
	b[10002].z=0;
	b[10002].a[0]=1;
	int C,T;
	cin>>C>>T;
	while(T--)
	{
		memset(f123456,0,sizeof f123456);
		memset(h,0,sizeof h);
		int n;
		cin>>n;
		for(int i=1;i<=n-1;i++)
		{
			int x,y;
			cin>>x>>y;
			f.add(x,y);
		}
		dfs1(1,0);
		cout<<(dfs2(1,0,0)-n+P)%P<<endl;
		/*
		for(int i=1;i<=n;i++)
		{
			cout<<i<<" - "<<b[i].z<<": ";
			for(int j=0;j<=b[i].z;j++)
				cout<<b[i].a[j]<<' ';
			cout<<endl;
		}
		for(int i=1;i<=n;i++)
		{
			cout<<i+5000<<" - "<<b[i+5000].z<<": ";
			for(int j=0;j<=b[i+5000].z;j++)
				cout<<b[i+5000].a[j]<<' ';
			cout<<endl;
		}
		*/
	}
	return 0;
}
// 08:30 - 10:30, samples passed (1386 ms), [48, 100] points
// 08:30 - 11:00, samples passed (1112 ms), [48, 100] points
// 12:30 - 13:00, samples passed (438 ms), [48, 100] points

