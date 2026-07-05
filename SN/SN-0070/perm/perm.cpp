#include "perm.h"
#include <bits/stdc++.h>
#define mid ((l+r+1)>>1)
#define maxn 30005
#define pi pair<int,int>
#define F first
#define S second

using namespace std;
void get ();
void init(int c, int t);
std::vector<int> perm(int n);
int query(int l, int r);

int n,p[maxn],p0,l,r,x,o;
int fa[maxn],ans[maxn],vis[maxn];
int fd (int x) { return fa[x]=(fa[x]==x?x:fd(fa[x])); }
void ff (int x,int y) { x=fd(x); fa[x]=x+1; ans[x]=y,vis[y]=1; }

int qaq[maxn]; int qu (int l,int r)
{
	if (l==0&&qaq[r]) return p[r];
	return query(l,r); 
}
void init (int c,int t)
{
	if (11<=c&&c<=12) o=1;
}
pi f (int l,int r,int x)
{
	pi ret={n,0}; while (l<=r)
	{
		int qq=qu(0,mid);
		if (qq>x) ret={mid,qq},r=mid-1;
		else l=mid+1;
	}	return ret;
}
void get ()
{
	p[n-1]=n,qaq[n-1]=1;
	int now=0,i=0; while (1)
	{
		pi pp=f(i,n-2,now);
		if (pp.F==n) break;
		p[pp.F]=pp.S;
		if (pp.S>0&&!p0) p0=pp.F;
		i=pp.F+1,now=pp.S;
	}
	for (int i=1;i<n;i++) p[i]=max(p[i],p[i-1]);
}
int fl ()
{
	while (l>0&&p[r]>x)
	{
		int pp=qu(--l,r);
		if (pp>x)
		{
			ff(l,x);
			for (int i=x+1;i<pp;i++) ff(l,i);
			x=pp; return 1;
		}
	}	return 0;
}
int fr ()
{
	while (r<n-1&&p[n-1]>x)
	{
		int pp=qu(l,++r);
		if (pp>x)
		{
			ff(r,x);
			for (int i=x+1;i<pp;i++) ff(l,i);
			x=pp; return 1;
		}
	}	return 0;
}
void work ()
{
	x=p[r]; for (int i=1;i<n;i++)
	{
		if (l==0) break;
		if (r==n-1||p[r+1]==x) ff(--l,i);
		else ff(++r,i); x=p[r];
	}
}
std::vector <int> rt;
std::vector<int> perm(int mm)
{
	n=mm; rt.clear();
	for (int i=0;i<=n;i++) p[i]=qaq[i]=vis[i]=0;
	get(); l=r=p0; ff(p0,0);
	if (o) work();
	else
	{
		for (int i=0;i<n;i++) fa[i]=i; fa[n]=-1;
		x=1; while (l>0||r<n-1)
			if (fl()+fr()==0) break;
	}
	for (int i=0;i<n;i++) if (!vis[i]) ff(0,i);
	for (int i=0;i<n;i++) rt.push_back(ans[i]);
	return rt;
}
#endif // PERM_H
