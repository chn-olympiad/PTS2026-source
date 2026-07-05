#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,L[30005],R[30005],pre[30005],fpr[30005],id[30005];
void init(int c,int t)
{
	C=c;
	return ;
}
int query(int l,int r);
struct BIT{
	int tr[30005];
	#define lowbit(x) (x&(-x))
	void clear(){memset(tr,0,sizeof tr);}
	void update(int u,int x){u++;while(u<=30000)tr[u]+=x,u+=lowbit(u);}
	int presum(int u){int ans=0;while(u){ans+=tr[u],u-=lowbit(u);}return ans;};
	int query(int l,int r){return presum(r)-(l-1<0?0:presum(l-1));}
}tr;
int find(int l,int r)
{
	r+=2;
	while(l+1<r)
	{
		int mid=(l+r)>>1;
		if(tr.query(l,mid)==mid-l+1) l=mid;
		else r=mid;
	}
	return r-1;
}
vector<int>perm(int n)
{
	tr.clear();
	for(int i=0;i<n;i++) R[i]=n,L[i]=0,id[i]=i;
	int l=-1,r=n;
	if(C!=9&&C!=10)while(l+1<r)
	{
		int mid=(l+r)>>1;
		if(query(0,mid)) r=mid;
		else l=mid;
	}
	else l=r=0;
	L[0]=R[0]=l=r;
	int Q=1,dir=-1;
	for(int i=1;i<n;i++)
	{
		while(Q>i&&i<n) L[i]=l+1,R[i]=r-1,++i;
		if(dir==-1) dir=(query(l,n-1));
		if(dir<=i)
		{
			while(l>=1)
			{
				l--;
				Q=query(l,r);
				if(Q>i)
				{
					L[i]=R[i]=l;
					dir=-1;
					break;
				}
			}
		}
		else
		{
			while(r<n-1)
			{
				r++;
				Q=query(l,r);
				if(Q>i)
				{
					L[i]=R[i]=r;
					break;
				}
			}
		}
	}
	sort(id,id+n,[](int a,int b){
		if(R[a]!=R[b])return R[a]<R[b];
		else return L[a]<L[b];
	});
	int num=0;
	vector<int>ans;
	for(int i=0;i<n;i++)
		ans.push_back(-1); // cout<<id[i]<<' '<<L[id[i]]<<' '<<R[id[i]]<<'\n';
	for(int i=0;i<n;i++)
	{
		int k=id[i],pos=find(L[k],R[k]);
		ans[pos]=k;
		tr.update(pos,1);
	}
	return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static