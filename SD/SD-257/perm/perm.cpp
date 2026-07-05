#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+10;
vector<int>ans;
int vis[N],d[N],tot,vis2[N],num,idx;
struct node{
	int x,id;
}t[N];
bool cmp(int x,int y){
	return x>y;
}
bool cmp1(node x,node y){
	return (x.x>y.x||(x.x==y.x&&x.id<y.id));
}
bool cmp2(node x,node y){
	return x.id>y.id;
}
void init(int c,int t){
	idx=c;
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
	return;
}
vector<int> perm(int n){
	tot=num=0;
	ans.clear();
	ans.resize(n);
	for(int i=0;i<n;i++)ans[i]=-1,vis[i]=0,vis2[i]=0;
	if(idx==11||idx==12){
		int pos=0;
		for(int i=n-2;i>=0;i--){
			int ret=query(0,i);
			ans[i+1]=ret;
			if(ret==0){
				pos=i;
				break;
			}
		}
		for(int i=1;i<=pos+1;i++){
			int ret=query(i,n-1);
			ans[i-1]=ret;
		}
		return ans;
	}
//	for(int i=0;i<n;i++)cin>>a[i];
	ans[n-1]=query(0,n-2);
	ans[0]=query(1,n-1);
	vis[ans[0]]=vis[ans[n-1]]=1;
	int tmp1=ans[n-1],tmp2=ans[0];
	for(int i=n-3;i>=0;i--){
		int ret=query(0,i);
		if(ret<tmp1)ans[i+1]=ret,vis[ret]=1,tmp1=ret;
		else if(ret==tmp1)vis2[i+1]=ret;
	}
	if(idx!=9&&idx!=10){
		for(int i=2;i<=n-1;i++){
			int ret=query(i,n-1);
			if(ret<tmp2)ans[i-1]=ret,vis[ret]=1,tmp2=ret;
			else if(ret==tmp2)vis2[i-1]=max(vis2[i-1],ret);
		}
	}
//	cout<<id<<"\n";
	for(int i=0;i<n;i++)if(!vis[i])d[++tot]=i;
	sort(d+1,d+1+tot,cmp);
//	for(int i=1;i<=tot;i++)cout<<d[i]<<" ";
//	cout<<"\n";
	for(int i=0;i<n;i++)if(ans[i]==-1)t[++num]={vis2[i],num};
//	for(int i=0;i<n;i++)if(ans[i]==-1)cout<<vis2[i]<<" ";
//	cout<<"\n";
	sort(t+1,t+1+num,cmp1);
//	for(int i=1;i<=num;i++)cout<<t[i].x<<" ";
//	cout<<"\n";
	for(int i=1;i<=num;i++)t[i]={d[i],t[i].id};
	sort(t+1,t+1+num,cmp2);
	for(int i=0;i<n;i++)if(ans[i]==-1)ans[i]=t[num--].x;
//	for(int i=0;i<n;i++)cout<<ans[i]<<" ";
//	cout<<"\n";
	return ans;
}
/*
0 1
6
4 2 3 5 0 1
*/
