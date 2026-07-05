#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int INF=1e9;
int a[1000005],mpos=0,spos=0;
bool vis[1000005];
struct node
{
	int val,l,r;
}p1[1000005],p2[1000005];
int rm1[1000005],rm2[1000005],tot1=0,tot2=0;
void init(int c,int t)
{
	return;
}
int askp(int tp,int n,int L,int R,int cc)
{
	int l=0,r=n-1,ans=0;
	if(tp==0) l=0,r=L;
	else l=R,r=n-1;
	while(l<=r)
	{
		int mid=(l+r)/2;
		int res=0;
		if(tp==0) res=query(mid,R);
		else res=query(L,mid);
		if(res>=cc+1)
		{
			ans=mid;
			if(tp==0) l=mid+1;
			else r=mid-1;
		}
		else
		{
			if(tp==0) r=mid-1;
			else l=mid+1;
		}
	}
	return ans;
}
void op(int tp,int id,int num)
{
	if(tp==1)
	{
		vis[num]=1;
		a[p1[id].l+rm1[id]]=num;
		rm1[id]--;
	}
	else
	{
		vis[num]=1;
		a[p2[id].r-rm2[id]]=num;
		rm2[id]--;
	}	
}
int ap(int tp,int num)
{
	if(tp==1)
	{
		for(int i=1;i<=tot1;i++)
		{
			if(p1[i].val!=num&&rm1[i]>=1) return i;
		}
		return INF;
	}
	else
	{
		for(int i=1;i<=tot2;i++)
		{
			if(p2[i].val!=num&&rm2[i]>=1) return i;
		}
		return INF;
	}
}
vector<int> otp(int n)
{
	vector<int>gp;
	tot1=0,tot2=0;
	for(int i=0;i<=n-1;i++)
	{
		if(a[i]!=-1) gp.push_back(i);
	}
	int id=-1;
	for(int i=0;i<(int)gp.size();i++)
	{
		p1[i]=p2[i]={0,0,0};
		if(gp[i]==mpos)
		{
			id=i;
			break;
		}
	}
	for(int i=id-1;i>=0;i--)
	{
		int res=query(gp[i],mpos);
		p1[++tot1]={res,gp[i],gp[i+1]};
		rm1[tot1]=gp[i+1]-gp[i]-1;
	}
	for(int i=id+1;i<(int)gp.size();i++)
	{
		int res=query(mpos,gp[i]);
		p2[++tot2]={res,gp[i-1],gp[i]};
		rm2[tot2]=gp[i]-gp[i-1]-1;
	}
	for(int i=0;i<=n-1;i++)
	{
		if(!vis[i])
		{
			int u=ap(1,i),v=ap(2,i);
			if(u==INF) op(2,v,i);
			else op(1,u,i);
		}
	}
	gp.clear();
	for(int i=0;i<=n-1;i++)
	{
		if(a[i]!=-1) gp.push_back(i);
	}
	int pt=0;
	for(int i=0;i<=n-1;i++)
	{
		if(!vis[i]) a[gp[pt]]=i,pt++;
	}
	vector<int>ans;
	for(int i=0;i<=n-1;i++) ans.push_back(a[i]); 
//	for(auto uu:ans) cerr<<uu<<" ";
//	cerr<<"\n";
	return ans;
}
vector<int>perm(int n)
{
	for(int i=0;i<=n+1;i++) a[i]=-1,vis[i]=0;
	mpos=0,spos=0;
	int l=0,r=n-1;
	while(l<=r)
	{
		int mid=(l+r)/2;
		int res=query(0,mid);
		if(res>=1) mpos=mid,r=mid-1;
		else l=mid+1;
	}
//	cerr<<"MPOS = "<<mpos<<"\n";
	if(query(mpos,n-1)==1)
	{
		l=0,r=mpos;
		while(l<=r)
		{
			int mid=(l+r)/2;
			int res=query(min(mpos,mid),max(mpos,mid));
			if(res>=2) spos=mid,l=mid+1;
			else r=mid-1;
		}
	}
	else if(query(0,mpos)==1)
	{
		l=mpos,r=n-1;
		while(l<=r)
		{
			int mid=(l+r)/2;
			int res=query(min(mpos,mid),max(mpos,mid));
			if(res>=2) spos=mid,r=mid-1;
			else l=mid+1;
		}
	}
//	cerr<<"SPOS = "<<spos<<"\n";
	int L=min(mpos,spos),R=max(mpos,spos);
	vis[0]=1,vis[1]=1;
	a[mpos]=0,a[spos]=1;
	for(int i=2;i<=n-1;i++)
	{
		int cur=query(L,R),cpos=0;
		if(cur==n)
		{
			return otp(n);
		}
		if(query(L,n-1)==cur) cpos=askp(0,n,L,R,cur);
		else cpos=askp(1,n,L,R,cur);
//		cerr<<"CPOS "<<cur<<" = "<<cpos<<"\n";
		vis[cur]=1,a[cpos]=cur;
		L=min(L,cpos),R=max(R,cpos);
	}
	return otp(n);
}
/*
0 1
6
4 2 3 5 0 1
* 
0 1
6
5 1 2 4 0 3

0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

0 1
6
0 5 4 1 3 2

0 1
10
9 0 3 5 7 6 8 2 1 4

0 2
10
0 3 2 4 5 7 6 9 8 1
5
4 0 3 1 2

0 1
20
13 11 10 3 2 1 0 4 5 6 7 8 9 12 14 15 16 17 18 19


*/
