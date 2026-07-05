#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
#define rep(i,l,r) for(int i=(l); i<=(r); ++i)
#define rep_(i,l,r) for(int i=(l); i>=(r); --i)
typedef vector<int> vi;
constexpr int N=30030;
struct BIT
{
	int n,tr[N];
	void Clear(int _) { n=_; rep(i,1,n) tr[i]=0; }
	void Add(int x,int z) { ++x; while(x<=n) tr[x]+=z,x+=x&-x; }
	int Sum(int x) { ++x; int s=0; while(x) s+=tr[x],x^=x&-x; return s; }
};
int pre[N],suf[N],mn[N],mx[N]; BIT bit;
void init(int cid,int t) { }
vi perm(int n)
{
	rep(i,0,n-1) pre[i]=suf[i]=0;
	int pos=0;
	pre[n-1]=n;
	rep_(i,n-2,0)
	{
		pre[i]=query(0,i);
		if(pre[i]==0) { pos=i+1; break; }
	}
	suf[0]=n;
	rep_(i,pos,1)
	{
		suf[i]=query(i,n-1);
	}
	int lstl=0;
	rep(i,0,n-1)
	{
		rep(j,lstl,pre[i]-1) mx[j]=i;
		lstl=pre[i];
	}
	int lstr=0;
	rep_(i,n-1,0)
	{
		rep(j,lstr,suf[i]-1) mn[j]=i;
		lstr=suf[i];
	}
	bit.Clear(n); vi ans(n);
	ans[mn[0]]=0,bit.Add(mn[0],1);
	rep(i,1,n-1)
	{
		int Ans=-1;
		if(mn[i]!=mn[i-1]) Ans=mn[i];
		if(mx[i]!=mx[i-1]) Ans=mx[i];
		if(mn[i]==mn[i-1]&&mx[i]==mx[i-1])
		{
			int L=mn[i],R=mx[i];
			while(L<=R)
			{
				int mid=L+R>>1;
				bit.Sum(mid)-bit.Sum(L-1)!=mid-L+1? (Ans=mid,R=mid-1):L=mid+1;
			}
		}
		ans[Ans]=i,bit.Add(Ans,1);
	}
	return ans;
}
#undef rep
#undef rep_