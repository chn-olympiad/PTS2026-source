#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int CCC;
int a[N];
bool f[N];
int lx[N];
int rx[N];
std::vector<int> ans;
void init(int c, int t) {
	CCC=c;
	return;
}
std::vector<int> perm(int n) {
	ans.clear();
	memset(lx,0,sizeof lx);
	memset(a,0,sizeof a);
	memset(rx,0,sizeof rx);
	memset(f,0,sizeof f);
	int lst=-1;
	int pos=0;
	for(int i=1;i<n;i++)
	{
		int x=query(i,n-1);
		if(x!=lst) a[i-1]=x;
		if(x==0)
		{
			pos=i-1;
			a[i-1]=0;
			break;
		}
		lst=x;
	}
	if(pos==0){a[n-1]=0; pos=n-1;}
	lst=-1;
	for(int i=n-2;i>=pos;i--)
	{
		int x=query(0,i);
		if(x!=lst) a[i+1]=x;
		if(x==0) break;
		lst=x;
	}
	for(int i=0;i<n;i++) if(a[i]||i==pos) {f[a[i]]=1;}
	for(int i=1;i<n;i++)
	{
		if(a[i-1]||i-1==pos) lx[i]=i-1;
		else lx[i]=lx[i-1];
	}
	rx[n-1]=n-1;
	for(int i=n-2;i>=0;i--)
	{
		if(a[i+1]||i+1==pos) rx[i]=i+1;
		else rx[i]=rx[i+1];
	}
	int cur=0;
	int L=pos,R=pos;
	while(cur<n)
	{
		while(cur<n&&f[cur]) cur++;
		if(cur==n) break;
		while(L>=0&&(a[L]||L==pos)) L--;
		while(R<n&&(a[R]||R==pos)) R++;
		if(L>=0&&a[lx[L]]<cur&&a[rx[L]]<cur){a[L]=cur;cur++;continue;}
		if(R<n&&a[lx[R]]<cur&&a[rx[R]]<cur){a[R]=cur;cur++;}
		if(L<0&&R>=n) break;
	}
	for(int i=0;i<n;i++)
	{
		ans.push_back(a[i]);
	}
	return ans;
}