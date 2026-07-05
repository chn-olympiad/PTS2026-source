#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int tot;
int c,t;
void init(int C,int T){
	c=C;t=T;
	return ;
}
vector<int>v;
int a[100005];
int b[100005];
queue<int>q;
int pre[100005],suf[100005];
int L[100005],R[100005];
vector<int> perm(int n){
	v.resize(n);
	for(int i=0;i<n;i++)a[i]=0;
	if(c==9||c==10){
		int now=0;
		for(int i=0;i<n;i++){
			b[i]=query(0,i);
			if(b[i]!=b[i-1]){
				a[i]=1;v[i]=b[i-1];
				for(int j=b[i-1]+1;j<=b[i]-1;j++){
					while(a[now])now++;
					a[now]=1;v[now]=j;
				}
			}
		}
		return v;
	}
	if(c==11||c==12){
		int l=0,r=n-1,mid,k;
		while(l<=r){
			mid=(l+r)/2;
			if(query(0,mid))k=mid,r=mid-1;
			else l=mid+1;
		} 
		l=r=k;v[k]=0;
		for(int i=1;i<n;i++){
			if(l==0)v[++r]=i;
			else if(r==n-1)v[--l]=i;
			else{
				int x=query(l-1,r);
				if(x==i)v[++r]=i;
				else v[--l]=i;
			}
		}
		return v;
	}
	if(c==13||c==14||c<=3&&c>=1){
		while(!q.empty())q.pop();
		/*
		int l=0,r=n-1,mid,sjh;
		while(l<=r){
			mid=(l+r)/2;
			if(query(0,mid)==1)sjh=mid,r=mid-1;
			else l=mid+1;
		}
		l=r=sjh;
		*/
		int l=0,r=0;
		for(int i=0;i<n;i++){
			if(query(i,i)==1)v[i]=0,l=r=i,a[i]=1;
		}
		int now=1;
		while(now<n){
			int f=1;
			if(query(l,n-1)==now)f=2;
			if(f==1){
				int L=r+1,R=n-1,mid,k,awa;
				while(L<=R){
					mid=(L+R)/2;
					int qwq=query(l,mid);
					if(qwq<=now)L=mid+1;
					else k=mid,awa=qwq,R=mid-1;
				}
				for(int i=r+1;i<k;i++)q.push(i);
				v[k]=now;r=k;a[k]=1;
				for(int j=now+1;j<awa;j++){
					int x=q.front();q.pop();
					a[x]=1;v[x]=j;
				}
				now=awa;
			}
			else{
				int L=0,R=l-1,mid,k,awa;
				while(L<=R){
					mid=(L+R)/2;
					int qwq=query(mid,r);
					if(qwq<=now)R=mid-1;
					else k=mid,awa=qwq,L=mid+1;
				}
				for(int i=k+1;i<l;i++)q.push(i);
				v[k]=now;l=k;a[k]=1;
				for(int j=now+1;j<awa;j++){
					int x=q.front();q.pop();
					a[x]=1;v[x]=j;
				}
				now=awa;
			}
		}
		return v;
	}
	if(c>=15||(c>=4&&c<=8)||c==0){
		for(int i=0;i<n;i++){
			pre[i]=query(0,i);suf[i]=query(i,n-1);
		}
		while(!q.empty())q.pop();
		int l=0,r=0;
		for(int i=0;i<n;i++){
			if(min(suf[i],pre[i])==1)v[i]=0,l=r=i,a[i]=1;
		}
		int now=1;
		while(now<n){
			int f=1;
			if(min(suf[l],pre[n-1])==now)f=2;
			if(f==1){
				int L=r+1,R=n-1,mid,k,awa;
				while(L<=R){
					mid=(L+R)/2;
					int qwq=min(suf[l],pre[mid]);
					if(qwq<=now)L=mid+1;
					else k=mid,awa=qwq,R=mid-1;
				}
				for(int i=r+1;i<k;i++)q.push(i);
				v[k]=now;r=k;a[k]=1;
				for(int j=now+1;j<awa;j++){
					int x=q.front();q.pop();
					a[x]=1;v[x]=j;
				}
				now=awa;
			}
			else{
				int L=0,R=l-1,mid,k,awa;
				while(L<=R){
					mid=(L+R)/2;
					int qwq=min(suf[mid],pre[r]);
					if(qwq<=now)R=mid-1;
					else k=mid,awa=qwq,L=mid+1;
				}
				for(int i=k+1;i<l;i++)q.push(i);
				v[k]=now;l=k;a[k]=1;
				for(int j=now+1;j<awa;j++){
					int x=q.front();q.pop();
					a[x]=1;v[x]=j;
				}
				now=awa;
			}
		}
		return v;
	}
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static

/*
9 2
10
0 2 5 4 3 8 7 9 1 6
10
0 4 6 3 7 8 2 9 1 5

11 2
17
16 14 13 12 11 9 8 4 2 1 0 3 5 6 7 10 15
8
7 6 3 2 0 1 4 5

只有 T1 有分，燃尽了 
*/
