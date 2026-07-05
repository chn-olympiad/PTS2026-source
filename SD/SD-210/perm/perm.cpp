#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10; 
const int inf=0x3f3f3f3f;
int C,T;
void init(int c,int t)
{
	C=c,T=t;
}
struct Node
{
	int l,r,id;
}a[N];
int pos[N];
int w[N],d[N];
int c[N];
int m;
int lowbit(int x)
{
	return x&(-x);
}
void ins(int p)
{
	p++;
	while(p<=m) c[p]++,p+=lowbit(p);
}
int qry(int p)
{
	p++;
	int res=0;
	while(p) res+=c[p],p-=lowbit(p);
	return res;
}
bool cmp(Node x,Node y)
{
	if(x.l==y.l) return x.r<y.r;
	return x.l>y.l;
}
void cl()
{
	for(int i=0;i<=m;i++) w[i]=0,pos[i]=-1,d[i]=m-1,c[i]=0;
}
std::vector<int> perm(int n)
{
	//0-base 
	m=n;
	std::vector<int> res(n);
	cl();
	int p=n-1;
	int pr=n;
	for(int i=1;i<=n-1;i++)
	{
		int q=query(i,n-1);
		if(q<pr)
		{
			pos[q]=i-1;
			pr=q;
		}
		if(q>0) w[q-1]=i;
		if(!q)
		{
			p=i-1;
			break;
		}
	}
	if(p==n-1) pos[0]=n-1;
	pr=n;
	for(int i=n-2;i>=p;i--)
	{
		int q=query(0,i);
		if(q<pr)
		{
			pos[q]=i+1;
			pr=q;
		}
		if(q>0) d[q-1]=i;
	}
	for(int i=n-1;i>=0;i--) w[i]=max(w[i],w[i+1]),d[i]=min(d[i],d[i+1]);
	for(int i=0;i<=n-1;i++)
	{
		if(pos[i]==-1) a[i]={w[i],d[i],i};
		else a[i]={inf,inf,inf},ins(pos[i]);
	}
	sort(a+0,a+n,cmp);
	for(int i=0;i<n;i++)
	{
		if(a[i].l==inf) continue;
		int l=a[i].l,r=a[i].r;
		int t=l;
		while(l<=r)
		{
			int mid=(l+r)>>1;
			if(qry(mid)-qry(l-1)==mid-l+1) l=mid+1;
			else r=mid-1,t=mid;
		}
		pos[a[i].id]=t,ins(t);
	}
	for(int i=0;i<=n-1;i++) res[pos[i]]=i;
	return res;
}
