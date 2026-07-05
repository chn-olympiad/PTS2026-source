#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[100010],b[100010],to[100010];
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	return;
}
vector<int> perm(int n){
	vector<int>ans(n);
	int d0;
	for(int i=n-2;i>=0;i--){
		a[i]=query(0,i);
		if(a[i]==0){
			d0=i+1;
			break;
		}
	}
	for(int i=1;i<=d0;i++){
		b[i]=query(i,n-1);
		if(b[i]==0)break;
	}
	for(int i=1;i<n;i++){
		if(b[i]!=b[i-1]){
			ans[i-1]=b[i];
			to[b[i]]=1;
		}
		if(b[i]==0)break;
	}
	for(int i=n-2;i>=0;i--){
		if(a[i]!=a[i+1]){
			ans[i+1]=a[i];
			to[a[i]]=1;
		}
		if(a[i]==0)break;
	}
	int j=0;
	for(int i=0;i<n;i++){
		if(!ans[i]&&i!=d0){
			while(to[j])j++;
			ans[i]=j;
			j++;
		}
	}
	for(int i=0;i<=n;i++){
		a[i]=b[i]=to[i]=0;
	}
	return ans;
}


