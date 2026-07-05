#include<bits/stdc++.h>
#include"perm.h"
#define vec vector<int>
#define pb push_back
using namespace std;
const int N=30005;
int C,p[N],f[N];
queue<int> q;
void init(int c,int t){C=c;return;}
vec sub(int n){
	int l=1,r=n,x=n-1;
	while(l<r){
		if(query(l-1,r-2)==x)p[r--]=x;
		else p[l++]=x;
		x--;
	}
	p[l]=0;
	vec ans;
	for(int i=1;i<=n;i++)ans.pb(p[i]);
	return ans;
}
vec perm(int n){
	if(C==11||C==12)return sub(n);
	int l=1,r=n;
	if(C==9||C==10)l=r=1;
	while(l<r){
		int m=(l+r+1)>>1,x=query(m-1,n-1);
		f[m]=x;
		if(x)l=m;
		else r=m-1;
	}
	for(int i=1;i<=n;i++)f[i]=-1;
	p[l]=0;int x=1;
	while(x<n){
		int y=x+1;
		if(!~f[l])f[l]=query(l-1,n-1);
		if(f[l]>=y){
			r++,x=query(l-1,r-1);
			while(x<y)q.push(r++),x=r<n?query(l-1,r-1):(~f[l]?f[l]:f[l]=query(l-1,r-1));
			p[r]=y-1;
			for(int i=y;i<=x-1;i++)p[q.front()]=i,q.pop();
		}
		else{
			l--,x=query(l-1,r-1);
			while(x<y)q.push(l--),x=r<n?query(l-1,r-1):(~f[l]?f[l]:f[l]=query(l-1,r-1));
			p[l]=y-1;
			for(int i=y;i<=x-1;i++)p[q.front()]=i,q.pop();
		}
	}
	vec ans;
	for(int i=1;i<=n;i++)ans.pb(p[i]);
	return ans;
}
