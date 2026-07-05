#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int n;
map<pair<int,int>,bool>mp1;
map<pair<int,int>,int>mp2;
int Q(int l,int r){
	if(mp1[{l,r}])
		return mp2[{l,r}];
	mp1[{l,r}]=1;
//	printf("query %d %d\n",l,r);
	return mp2[{l,r}]=((l==0&&r==n-1)?n:query(l,r));
}
priority_queue<int>qi;
int init1(int l,int r){
	if(l==r)
		return l;
	int mid=(l+r)>>1;
	if(Q(l,mid)==0)
		return init1(mid+1,r);
	return init1(l,mid);
}
const int N=3e4+5;
bool vis[N];
int findmin(){
	int now=qi.top();
	while(vis[-now]){
		qi.pop();
		now=qi.top();
	}
	return -now;
}
void del(int x){
	vis[x]=1;
//	printf("---%d\n",x);
//	printf("del %d\n",x);
}
void init(int l,int r){
	
}
vector<int>perm(int len){
	mp1.clear();
	mp2.clear();
	while(!qi.empty())
		qi.pop();
	n=len;
	vector<int>a(n);
	for(int i=0;i<n;i++){
		a[i]=-1;
		vis[i]=0;
		qi.push(-i);
	}
	int nl=init1(0,n-1),nr=nl;
	del(a[nl]=0);
	for(int i=1;i<n;i++){
		int na=-1,ck=0,l=0,r=nl-1;
//		printf("--- %d %d %d %d\n",l,r,nl,nr);
		if(nl==0&&nr==n-1){
			for(int j=0;j<n;j++)
				if(a[j]<0)
					a[j]=i++;
			break;
		}
		while(l<=r){
			int mid=(l+r)>>1;
			int check=Q(mid,nr)-1;
			if(check>=i){
				na=mid;
				l=mid+1;
				ck=check;
			}
			else
				r=mid-1;
		}
		if(na>=0){
			a[na]=i;
			del(i);
			nl=na;
			for(int j=nl;j<=nr&&i+1<=ck;j++){
				if(a[j]<0){
					a[j]=++i;
					del(a[j]);
				}
			}
			i=ck;
			continue;
		}
		l=nr+1,r=n-1;
		while(l<=r){
			int mid=(l+r)>>1;
			int check=Q(nl,mid)-1;
			if(check>=i){
				na=mid;
				r=mid-1;
				ck=check;
			}
			else
				l=mid+1;
		}
//		printf("...\n");
		a[na]=i;
		del(i);
		nr=na;
		for(int j=nl;j<=nr&&i+1<=ck;j++){
			if(a[j]<0){
				a[j]=++i;
				del(a[j]);
			}
		}
		i=ck;
	}
	for(int i=0;i<n;i++)
		if(a[i]<0){
			a[i]=findmin();
			del(a[i]);
		}
	return a;
}
//int main(){
//	
//	return 0;
//}