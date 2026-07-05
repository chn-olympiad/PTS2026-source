#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,l,r,pos,nxt[60004],pre[60004];
int ll,lr,lx,ans[60004],nl[30004],nr[30004];
bool ok[60004];
vector<int>ret;
inline void Get0(int n){
	int gl=0,gr=n-1;
	while(gr>gl){
		int mid=(gl+gr)>>1;
		int x=query(l,mid);
		if(x==0)gl=mid+1;
		else gr=mid;
	}
	l=r=gl;
}
inline void Getx(int n,int v){
	int gl,gr,qr;
	if(nl[v]>0)qr=v+1; 
	else qr=query(0,r);
	if(l!=0&&qr>v){
		for(int i=v+1;i<qr;i++)nl[i]=0;
		gl=0,gr=l-1;
		if(nl[v]>0)gl=nl[v];
//		if(nr[v]>0)gr=nr[v];
		int lasx=qr,lasw=-1;
		while(gr>=gl){
			int mid=(gl+gr)>>1;
			int x=query(mid,r);
			if(x>v){
				pos=mid,gl=mid+1;
				for(int i=v+1;i<x;i++)nl[i]=mid;
//				if(lasw==1){
//					for(int i=x;i<lasx;i++)nr[i]=mid-1;
//				}
				lasw=1;
			}
			else {
				gr=mid-1;
				lasw=0;
			}
			lasx=x;
		}
		return ;
	}
	else{
		gl=r+1,gr=n-1;
		if(nr[v]>0)gr=nr[v];
		while(gr>=gl){
			int mid=(gl+gr)>>1;
			int x=query(l,mid);
			if(x>v){
				pos=mid,gr=mid-1;
				for(int i=v+1;i<x;i++)nr[i]=mid;
			}
			else gl=mid+1;
		}
		return ;
	}
}
void init(int c,int t){
	C=c;
	return ;
}
vector<int>perm(int n){
	for(int i=0;i<=n;i++)nxt[i]=i+1,pre[i]=i-1,ok[i]=1,nl[i]=nr[i]=-1;
	pre[0]=0;
	nxt[n-1]=n-1;
	Get0(n);
	ans[l]=0,ok[l]=0;
	int cnt=1;
	for(int i=1;i<n;i++){
		int x;
		cnt++;
		if(ll==l&&lr==r)x=lx;
		else ll=l,lr=r,lx=x=query(l,r);
		if(x>i){
			int j=nxt[l];
			while(j<r){
				if(ok[j]){
					int u=pre[j],v=nxt[j];
					nxt[u]=v,pre[v]=u;
					ok[j]=0,ans[j]=i;
					break;
				}
				j=nxt[j];
			}
		}
		else{
			Getx(n,i);
			l=min(l,pos),r=max(r,pos);
			ans[pos]=i,ok[pos]=0;
			int u=pre[pos],v=nxt[pos];
			nxt[u]=v,pre[v]=u;
		}
	}
	ret.clear();
	for(int i=0;i<n;i++){
		ret.push_back(ans[i]);
	}
	return ret;
}
