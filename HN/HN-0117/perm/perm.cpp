#include<bits/stdc++.h>
#include "perm.h"
using namespace std; 	
#define rep(i,l,r,k) for(int i=l;i<=r;i+=k)
#define rrep(i,r,l,k) for(int i=r;i>=l;i-=k)
#define loop(i,s,e,n) for(int i=s;i!=e;i=n)
constexpr int N=3e4+5;
int pos[N],tmp[N],mex[N];
int findL(int x,int n,int v)//find v in [0,x]
{
	int l=0,r=x,res=-1;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(query(mid,n-1)>v)l=mid+1,res=mid;
		else r=mid-1;
	}
	return res;
}
int findR(int x,int n,int v)//find v in [x,n-1]
{
	int l=x,r=n-1,res=-1;
	while(l<=r)
	{
		int mid=(l+r)>>1;
		if(query(0,mid)>v)r=mid-1,res=mid;
		else l=mid+1;
	}
	return res;
}
int tid;
void init(int c,int t)
{
	tid=c;
}
vector<int>perm(int n)
{
	if(tid==9||tid==10)
	{
		set<int>st;
		rep(i,0,n-1,1)mex[i]=query(0,i),tmp[i]=pos[i]=-1,st.insert(i);
		tmp[0]=0;pos[0]=0;
		st.erase(0);
		rep(i,1,n-1,1)if(mex[i]!=mex[i-1])pos[tmp[i]=mex[i-1]]=i,st.erase(i);
		rep(i,0,n-1,1)if(pos[i]==-1)
		{
			tmp[*st.upper_bound(0)]=i;
			st.erase(*st.upper_bound(0));
		}
		vector<int>ans;
		rep(i,0,n-1,1)ans.emplace_back(tmp[i]);
		return ans;
	}
	if(n==1)return vector<int>{0};
	set<int>st;
	rep(i,0,n-1,1)pos[i]=-1,st.insert(i);
	pos[0]=findL(n-1,n,0);
	if(tid==11||tid==12)
	{
		st.erase(pos[0]);
		int l=pos[0],r=pos[0];
		rep(i,1,n-1,1)
		{
			if(l&&query(l-1,r)==i+1)--l,pos[i]=l;
			else ++r,pos[i]=r;
		}
		rep(i,0,n-1,1)tmp[pos[i]]=i;
		vector<int>ans;
		rep(i,0,n-1,1)ans.emplace_back(tmp[i]);
		return ans;
	}
	if(pos[0]&&query(0,pos[0])>1)pos[1]=findL(pos[0]-1,n,1);
	else pos[1]=findR(pos[0]+1,n,1);
	int L=pos[0],R=pos[1];
	st.erase(pos[0]);st.erase(pos[1]);
	if(L>R)swap(L,R);
	rep(i,2,n-1,1)
	{
		if(query(L,R)>i)
		{
			pos[i]=*st.upper_bound(L);
			st.erase(pos[i]);
		}
		else if(query(0,R)>i)
		{
			pos[i]=findL(L,n,i);
			st.erase(pos[i]);
		}
		else
		{
			pos[i]=findR(R,n,i);
			st.erase(pos[i]);
		}
		L=min(L,pos[i]),R=max(R,pos[i]);
	}
	rep(i,0,n-1,1)tmp[pos[i]]=i;
	vector<int>ans;
	rep(i,0,n-1,1)ans.emplace_back(tmp[i]);
	return ans;
}
/*
Day1<Day2  
*/
