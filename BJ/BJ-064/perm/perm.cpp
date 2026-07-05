#include<bits/stdc++.h>
#include "perm.h"
#define ll long long
#define endl '\n'
using namespace std;
const int maxn=3e4+10;
const int maxm=1e2+10;
int C,n,a[maxn],qry[maxm][maxm];
bool vis[maxn];
vector<int> e;
void init(int c,int t){C=c;return;}
bool f[maxn];
inline bool chk(int r){
	int it=0;
	for(int i=0;i<n;i++) f[i]=0;
	for(int i=r;i;i--){
		f[a[i]]=1;
		while(f[it]) it++;
		if(qry[i][r]!=it) return 0;
	}
	return 1;
}
void dfs(int x){
	if(x==n+1){
		e.clear();
		for(int i=1;i<=n;i++)
			e.emplace_back(a[i]);
		return;
	}
	for(int i=0;i<n;i++){
		if(vis[i]) continue;
		vis[i]=1;
		a[x]=i;
		if(chk(x)) dfs(x+1);
		vis[i]=0;
	}
}
vector<int> perm(int N){
	n=N;e.clear();
	if(n<=10){
		for(int i=1;i<=n;i++)
			for(int j=i;j<=n;j++)
				qry[i][j]=query(i-1,j-1);
		dfs(1);
		return e;
	}
	int l=0,r=n-1,k=-1;
	while(l<=r){
		int mid=l+r>>1;
		if(query(0,mid)>0) r=mid-1,k=mid;
		else l=mid+1;
	}
	l=r=k;
	int pre=1;
	int cur=0;
	while(l>0&&r<n-1){
		if(query(l-1,r)>pre) a[--l]=++cur;
		else a[++r]=++cur;
		pre++;
	}
	while(l>0) a[--l]=++cur;
	while(r<n-1) a[++r]=++cur;
	e.clear();
	for(int i=0;i<n;i++) e.emplace_back(a[i]);
	return e;
}
