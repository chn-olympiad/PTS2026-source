#include<bits/stdc++.h>
#include<vector>
#include "perm.h"
int csbh,nd;
void init(int c, int t) {
	csbh=c;
    return;
}
int a[30005],u[30005],l[30005],r[30005],gg,ans[30005];
void dfs(int x){
	if(x==nd+1){
		gg=1;
		for(int i=0;i<=nd;i++){
			ans[i]=a[i];
		}
		return;
	}
	if(gg)return;
	if(a[x]!=-1)dfs(x+1);
	for(int i=std::max(l[x],r[x])+1;i<=nd;i++){
		if(!u[i]){
			u[i]=1;
			a[x]=i;
			dfs(x+1);
			u[i]=0;
		}
	}
}
std::vector<int> perm(int n) {
	nd=n-1;
	int sz,k,h;
	std::vector<int>an;
	memset(a,0,sizeof(a));
	memset(u,0,sizeof(u));
	if(9<=csbh&&csbh<=10){
		k=1e9;
		for(int i=n-2;i>=0;i--){
			sz=query(0,i);
			if(sz!=k)a[i+1]=sz;
			k=sz;
			u[sz]=1;
		}
		a[0]=0;
		u[0]=1;
		h=n-1;
		for(int i=n-1;i>=1;i--){
			if(a[i]==0){
				while(u[h])h--;
				a[i]=h;
				u[h]=1;
			}
		}
		for(int i=0;i<=n-1;i++){
			an.push_back(a[i]);
		}
		return an;
	}
	if(11<=csbh&&csbh<=12){
		int i;
		for(i=n-2;i>=0;i--){
			sz=query(0,i);
			a[i+1]=sz;
			if(sz==0)break;
		}
		for(int j=1;j<=i+1;j++){
			sz=query(j,n-1);
			a[j-1]=sz;
		}
		for(int i=0;i<=n-1;i++){
			an.push_back(a[i]);
		}
		return an;
	}
	//if(1<=csbh&&csbh<=3){
		memset(l,0,sizeof(l));
		memset(r,0,sizeof(r));
		a[0]=-1;
		int zdddf=n;
		for(int i=1;i<=n-1;i++){
			a[i]=-1;
			sz=query(i,n-1);
			l[i]=sz;
			if(sz==0){
				zdddf=i;
				break;
			}
		}
		for(int i=n-2;i>=zdddf-1;i--){
			sz=query(0,i);
			r[i]=sz;
			if(sz==0)break;
		}
		for(int i=1;i<n-1;i++){
			if(l[i]!=l[i-1]){
				a[i-1]=l[i];
				u[l[i]]=1;
			}
			if(r[i]!=r[i+1]){
				a[i+1]=r[i];
				u[r[i]]=1;
			}
		}
		if(l[n-1]!=l[n-2]){
			a[n-2]=l[n-1];
			u[l[n-1]]=1;
		}
		if(r[0]!=r[1]){
			a[1]=r[0];
			u[r[0]]=1;
		}
		gg=0;
		dfs(0);
		for(int i=0;i<=n-1;i++){
			an.push_back(a[i]);
		}
		return an;
	//}
}
