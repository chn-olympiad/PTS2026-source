#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<map>
#include<ctime>
#include<random>
#define pr pair<int,int>
#define mkp make_pair
#include "perm.h"
using namespace std;
const int N=3e4+10;
int n,m,s,l,L,R,a[N],now,rem[N],tp,testid;
map<pr,int>mp;
void init(int c,int t)
{
	testid=c;
	return ;
}
int Q(int l,int r)
{
//	if(A[l][r])
//		return A[l][r];
//	return A[l][r]=query(l-1,r-1);
	if(mp.find(mkp(l,r))!=mp.end())
		return mp[mkp(l,r)];
	return mp[mkp(l,r)]=query(l-1,r-1);
}
void pre()
{
	int l=1,r=n;
//	cerr<<l<<" "<<r<<endl;
	while(l<r)
	{
//		cerr<<l<<" "<<r<<endl; 
		int mid=(l+r)>>1;
		if(Q(l,mid))
			r=mid;
		else
			l=mid+1;
	}
	a[L=R=l]=0;
	now=1;
}
bool workL(bool tag)
{
	if(L==1)
		return 0;
	if(!tag)
		if(Q(1,R)==now)
			return 0;
	int l=1,r=L-1,X=0;
//		cout<<L<<" "<<R<<endl;
//		cout<<Q(1,R)<<endl;
//		puts("QWQ");
	while(l<r)
	{
		int mid=(l+r)>>1;
		int val=Q(mid+1,R);
		if(val!=now)
		{
			l=mid+1;
			X=val;
		}
		else
			r=mid;
	}
	if(!X)
		X=Q(1,R);
	for(int i=l+1;i<L;i++)
		rem[++tp]=i;
	for(int i=now+1;i<X;i++)
		a[rem[tp--]]=i;
	a[l]=now;
	now=X;
	L=l;
	return 1;
}
bool workR(bool tag)
{
	if(R==n)
		return 0;
	if(!tag)
		if(Q(L,n)==now)
			return 0;
	int l=R+1,r=n,X=0;
	while(l<r)
	{
		int mid=(l+r)>>1;
		int val=Q(L,mid);
		if(val!=now)
		{
			X=val;
			r=mid;
		}
		else
			l=mid+1;
	}
	if(!X)
		X=Q(L,n);
	for(int i=R+1;i<l;i++)
		rem[++tp]=i;
	for(int i=now+1;i<X;i++)
		a[rem[tp--]]=i;
	a[l]=now;
	now=X;
	R=l;
	return 1;
}
vector<int> perm(int n1)
{
	n=n1;
	vector<int>ans(n);
	mp.clear();
	tp=0;
	memset(a,-1,sizeof(a)); 
	if(testid==13||testid==14)
	{
		int L=1,R=n,now=n-1;
		while(L!=R)
		{
			if(Q(L+1,R)==now)
				a[L++]=now;
			else
				a[R--]=now;
			now--;
//			cout<<L<<" "<<R<<endl;
		}
		a[L]=0;
		for(int i=1;i<=n;i++)
			ans[i-1]=a[i];
		return ans;
	}
//	cerr<<"QWQ"<<endl;
	pre();
//	puts("QWQ");
//	freopen("qwq.out","w",stdout);
	if(testid==13||testid==14)
	{
		while(L>1||R<n)
		{
			if(L==1)
			{
				a[++R]=now++;
				continue;
			}
			if(R==n)
			{
				a[--L]=now++;
				continue;
			}
			if(Q(L-1,R)!=now)
				a[--L]=now;
			else
				a[++R]=now;
			now++;
//			cout<<L<<" "<<R<<" "<<now<<" "<<Q(L,R)<<endl;
		}
		for(int i=1;i<=n;i++)
		{
			ans[i-1]=a[i];
//			cout<<a[i]<<" ";
		}
		return ans;
	}
	while(L>1||R<n)
	{
//		cout<<"A"<<L<<" "<<R<<" "<<now<<endl;
		int A=L-1,B=n-R;
		if(A<B)
		{
			if(!workR(0))
				workL(1);
			else
				while(workR(0));
		}
		else
			if(!workL(0))
				workR(1);
			else
				while(workL(0));
	}
	for(int i=1;i<=n;i++)
		if(a[i]==-1)
			a[i]=now++;
//	for(int i=1;i<=n;i++)
//		cerr<<a[i]<<" ";
//	puts("");
	for(int i=1;i<=n;i++)
		ans[i-1]=a[i];
    return ans;
}
