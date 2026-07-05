#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int num,p[25],ans[25][25],ppos,pos[30005],ak[30005];
bool vis[25],used[25],tlm[30005],use[30005];
vector<int> a;
void dfs(int dep){
	if(dep==num){
		bool flag=true;
		for(int l=0;l<=ppos;l++){
			for(int r=ppos;r<num;r++){
				for(int o=0;o<=num;o++)used[o]=false;
				for(int o=l;o<=r;o++)used[p[o]]=true;
				int res=0;
				for(int o=0;o<=15;o++){
					if(!used[o]){
						res=o;
						break;
					}
				}
				flag&=res==ans[l][r];
			}
		}
		if(flag){
			for(int i=0;i<num;i++)a[i]=p[i];
		}
		return ;
	}
	if(dep==ppos){
		p[dep]=0;
		dfs(dep+1);
		p[dep]=-1;
		return ;
	}
	for(int i=1;i<num;i++){
		if(!vis[i]){
			p[dep]=i,vis[i]=true;
			dfs(dep+1);
			p[dep]=0,vis[i]=false;
		}
	}
}
void init(int c,int t){ return ; }
std::vector<int> perm(int n){
	num=n;
	for(int i=0;i<=n;i++)pos[i]=0;
	memset(tlm,0,sizeof tlm),memset(use,0,sizeof use);
	a.clear();
	if(n<=10){
		memset(p,-1,sizeof p);
		for(int i=0;i<=n;i++){
			for(int j=0;j<=n;j++){
				ans[i][j]=0;
			}
		}
		int l=0,r=n-1;
		while(l!=r){
			int mid=(l+r)/2;
			if(query(l,mid)!=0)r=mid;
			else l=mid+1;
		}
		ppos=l;
		for(int i=0;i<=l;i++){
			for(int j=l;j<n;j++){
				ans[i][j]=query(i,j);
			}
		}
		a.resize(n);
		dfs(0);
		return a;
	}
	if(query(0,0)==1){
		pos[0]=0;
		int i;
		for(i=1;i<n;i++){
			if(query(0,pos[i-1])>=i+1){
				break;
			}
			int l=min(n-1,pos[i-1]+1),r=n-1;
			while(l<r){
				int mid=(l+r)/2;
//				cout<<i<<" "<<l<<" "<<r<<'\n';
				if(query(0,mid)>=i+1)r=mid;
				else l=mid+1;
			}
			pos[i]=r;
//			cout<<i<<" "<<pos[i]<<'\n';
		}
		int tmp=n-1;
		a.resize(n);
		for(int j=0;j<i;j++)a[pos[j]]=j,tlm[pos[j]]=true,ak[pos[j]]=query(0,pos[j]),use[j]=true;
		for(int j=1;j<i;j++){
			int nw=j+1;
			for(int o=pos[j-1]+1;nw<ak[pos[j]];o++){
				a[o]=nw,nw++,tlm[o]=true;
			}
			for(int o=pos[j-1]+1;o<=pos[j]-1;o++){
				if(!tlm[o])a[o]=tmp--;
			}
		}
		for(int j=n-1;j>=pos[i-1]+1;j--)a[j]=tmp--;
//		for(int i=0;i<n;i++)cout<<a[i]<<" \n"[i==n-1];
		return a;
	}
	int l=0,r=n-1;
	a.resize(n);
	while(l!=r){
		int mid=(l+r)/2;
		if(query(l,mid)!=0)r=mid;
		else l=mid+1;
	}
	for(int i=0;i<n;i++){
		if(i==l)a[i]=0;
		else a[i]=i+(i<l);
	}
	return a;
}

