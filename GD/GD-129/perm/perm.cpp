#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned ll 
#define pb emplace_back
using namespace std;
const int N=30005;
void init(int c, int t)
{
    return;
}
vector<int>E;
int stk[N],top;
bool vis[N];
vector<int> perm(int n) 
{
	if(n==1) return vector<int>{0};
	E.resize(n);
	for(int i=0;i<n;i++) E[i]=-1,vis[i]=0;
	int L=N,R=N;
	int l=0,r=n-1;
	top=0;
	while(l<r)
	{
		if(L<R)
		{
			int w=query(max(l-1,0),r-1);
			if(w<R) R=w,E[r]=w,vis[w]=1;
			else stk[++top]=r;
			--r;
		}
		else
		{
			int w=query(l+1,min(r+1,n-1));
			if(w<L) L=w,E[l]=w,vis[w]=1;
			else stk[++top]=l;
			++l;
		}
	}
	stk[++top]=l;
	for(int i=0;i<n;i++)
		if(!vis[i]) E[stk[top--]]=i;
	return E;
}
/*
1 1
5
2 3 0 4 1
*/
