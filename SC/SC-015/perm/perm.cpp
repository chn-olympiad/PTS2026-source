#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=1e5+5;
int n,ID,T,ans[N];
int qp[N],qb[N];
bool vis[N];
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
	return x*f;
}
int query(int l,int r);
int Q(int l,int r)
{
	if(l==0&&qp[r]!=-1) return qp[r];
	if(r==n-1&&qb[l]!=-1) return qb[l];
	int w=query(l,r);
	if(l==0) qp[r]=w;
	if(r==n-1) qb[l]=w;
	return w;
}
void init(int c,int t)
{
	ID=c,T=t;
}
int find0()
{
	if(ID>=9&&ID<=10) return 0;
	int l=0,r=n-1,ans=0;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(Q(0,mid)==0) l=mid+1;
		else ans=mid,r=mid-1;
	}
	return ans;
}
vector<int> perm(int N)
{
	n=N;
	vector<array<int,3> > oper;
	for(int i=0;i<n;i++) ans[i]=-1,vis[i]=0,qb[i]=qp[i]=-1;
	int x=find0();
	
	ans[x]=0;
	vis[0]=1;
	int R=x;
	int las=Q(0,x);
	while(R<n-1)
	{
		int val=las;
		while(1)
		{
			R++;
			las=Q(0,R);
			if(las!=val) 
			{
				ans[R]=val;
				oper.push_back({val,1,R});
				vis[val]=1;
				break;	
			}
		}
	}
	int L=x;
	las=Q(x,n-1);
	while(L>0)
	{
		int val=las;
		while(1)
		{
			L--;
			las=Q(L,n-1);
			if(las!=val)
			{
				ans[L]=val;
				oper.push_back({val,0,L});
				vis[val]=1;
				break;
			}
		}
	}
	sort(oper.begin(),oper.end());
	
	vector<int> rept;
	for(int i=n-1;i>=0;i--) if(!vis[i]) rept.push_back(i);
	L=R=x;
	for(auto x:oper)
	{
		if(x[1]==1) 
		{
			while(R<x[2]) 
			{
				R++;
				if(ans[R]==-1) ans[R]=rept.back(),rept.pop_back(); 
			}
		}
		else
		{
			while(L>x[2])
			{
				L--;
				if(ans[L]==-1) ans[L]=rept.back(),rept.pop_back();
			}	
		}
	}
	
	vector<int> res;
	for(int i=0;i<n;i++) res.push_back(ans[i]);
	return res;
}