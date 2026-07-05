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
	int nxt=0;
	for(int i=0;i<n;i++) R[i]=n,L[i]=0,id[i]=i;
	for(int i=0;i<n;i++)
	{
		pre[i]=query(0,i);
		if(pre[i]>nxt)
		{
			L[nxt]=R[nxt]=i;
			// cout<<"point:"<<nxt<<'\n';
			nxt=pre[i];
		}
	}
	// for(int i=0;i<n;i++) cout<<i<<' '<<L[i]<<' '<<R[i]<<'\n';
	nxt=0;
	for(int i=0;i<n;i++)
	{
		if(pre[i]>nxt&&L[pre[i]])
		{
			for(int j=nxt+1;j<pre[i];j++)
			{
				R[j]=min(R[pre[i]]-1,R[j]);
			}
			nxt=pre[i];
		}
	}
	nxt=0;
	if(C!=9&&C!=10)
	{
		for(int i=n-1;i>=0;i--)
		{
			fpr[i]=query(i,n-1);
			if(fpr[i]>nxt)
			{
				L[nxt]=R[nxt]=i;
				// cout<<"point:"<<nxt<<'\n';
				nxt=fpr[i];
			}
		}
		nxt=0;
		for(int i=n-1;i>=0;i--)
		{
			if(fpr[i]>nxt&&R[fpr[i]]!=n+1)
			{
				for(int j=nxt+1;j<fpr[i];j++)
				{
					L[j]=max(L[fpr[i]]+1,L[j]);
				}
				nxt=fpr[i];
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
		ans.push_back(i),cout<<id[i]<<' '<<L[id[i]]<<' '<<R[id[i]]<<'\n';
	for(int i=0;i<n;i++)
	{
		int k=id[i],pos=find(L[k],R[k]);
		ans[pos]=k;
		tr.update(pos,1);
	}
	return ans;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static