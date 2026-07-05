#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
const int N=2010;
int n,m,s,l,u[N<<1],v[N<<1],first[N],nxt[N<<1],tpedge,fa[N];
inline int read()
{
	char x=getchar();
	int ans=0;
	while(x<'0'||x>'9')
		x=getchar();
	while(x>='0'&&x<='9')
	{
		ans=(ans<<1)+(ans<<3)+(x^48);
		x=getchar();
	}
	return ans;
}
void addedge(int a,int b)
{
	tpedge++;
	v[tpedge]=b;
	nxt[tpedge]=first[a];
	first[a]=tpedge;
}
struct point
{
	vector<point>vec;
}E;
bool operator == (point a,point b)
{
	if(a.vec.size()!=b.vec.size())
		return false;
	if(a.vec.empty())
		return true;
	for(int i=0;i<(int)a.vec.size();i++)
		if(!(a.vec[i]==b.vec[i]))
			return false;
	return true;
}
bool operator != (point a,point b)
{
	return !(a==b);
}
bool operator < (point a,point b)
{
	if(b==E)
		return false;
	if(a==E&&b!=E)
		return true;
	for(int i=0;i<(int)min(a.vec.size(),b.vec.size());i++)
	{
		if(a.vec[i]<b.vec[i])
			return true;
		if(b.vec[i]<a.vec[i])
			return false;
	}
	return a.vec.size()<b.vec.size();
}
bool cmp(point a,point b)
{
	return !(a<b);
}
vector<point>a[N];
void dfs(int x)
{
	for(int i=first[x];i;i=nxt[i])
	{
		int y=v[i];
		if(y==fa[x])
			continue;
		fa[y]=x;
		dfs(y);
	}
	if(a[x].empty())
		a[x].push_back(E);
	for(int p=fa[x];p;p=fa[p])
		a[p].push_back((point){a[x]});
	sort(a[x].begin(),a[x].end(),cmp);
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
//	freopen("qwq.out","w",stdout);
	read();
	n=read();
	for(int i=1;i<n;i++)
	{
		int a=read(),b=read();
		addedge(a,b),addedge(b,a);
	}
	for(m=read();m;m--)
	{
		int x=read(),y=read();
		read();read();
		int r=read();
		for(int i=1;i<=n;i++)
			a[i].clear(),fa[i]=0;
		dfs(x);
		int cnt=1;
		for(int i=1;i<=n;i++)
			if((point){a[y]}<(point){a[i]})
				cnt++;
		if(cnt<=r)
			puts("1");
		else
			puts("0");
	}
}
