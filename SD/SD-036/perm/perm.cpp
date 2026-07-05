#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

const int N = 3e4 + 10;

vector<int>a;
int qry[N];
int T=0;
void init(int c, int t) {
    if(c==9||c==10) T=1;
	return;
}
int zero(int n)
{
	int l=0,r=n-1;
	while(l<r)
	{
		int mid=(l+r>>1);
		if(query(l,mid)>0) r=mid;
		else l=mid+1;
	}
	return l;
}
stack<int>q;
int get(int r)
{
	if(qry[r]!=-1) return qry[r];
	return qry[r]=query(0,r);
} 
void grow(int n,int &l,int &r,int &k)  //find_k
{ 
	int pl=l,pr=r;
	if(r==n-1||(l>0&&get(r)>k))
	{
		while(l>0&&(l==pl||query(l,r)<=k)){l--;q.push(l);}
		int nk=query(l,r);//cout<<k<<" "<<nk<<"\n";
		a[q.top()]=k;q.pop();
		for(int i=k+1;i<nk;i++) a[q.top()]=i,q.pop();
		k=nk;
	}
	else
	{
		while(r<n-1&&(r==pr||query(l,r)<=k)){r++;q.push(r);}
		int nk=query(l,r);//cout<<k<<" "<<nk<<"\n";
		a[q.top()]=k;q.pop();
		for(int i=k+1;i<nk;i++) a[q.top()]=i,q.pop();
		k=nk;
	}
//	for(auto v : a)cout<<v<<" ";cout<<"\n";
}
std::vector<int> perm(int n) {
	a.clear();
	a.resize(n);
	for(int i=0;i<n;i++) qry[i]=-1;
	while(!q.empty()) q.pop();
	int l=(T?0:zero(n)),r=l,k=1;
	while(1)
	{
		if(k>n||l<=0&&r>=n-1) break;
		grow(n,l,r,k);
//		cout<<l<<" "<<r<<"---\n";
	}
//	cout<<"-------\n";
	return a;
}
