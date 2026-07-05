#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
	return;
}
int a[100005],b[100005],c[100005],vis[100005];
vector<int> perm(int n){
	for(int i=0;i<=n+1;i++) a[i]=b[i]=vis[i]=0,c[i]=-1;
	b[1]=n,a[n]=n;
	int p=n;
	for(int i=2;i<=n;i++){
		b[i]=query(i-1,n-1);
		if(!b[i]){
			p=i-1;
			break;
		}
	}
	for(int i=p;i<n;i++) a[i]=query(0,i-1);
	int cnt=0;
	for(int i=1;i<=n;i++){
		if(a[i]!=a[i-1]) c[i]=a[i-1],vis[c[i]]=1;
		if(b[i]!=b[i+1]) c[i]=b[i+1],vis[c[i]]=1;
	}
	vector<int> tmp;
	for(int i=1;i<=n;i++){
		if(c[i]==-1) tmp.push_back(i);
		else{
			for(int j=a[i-1]+1;j<a[i];j++){
				if(vis[j]) continue;
				c[tmp.back()]=j,vis[j]=1;
				tmp.pop_back();
			}
		}
	}
	vector<int> ans;
	for(int i=1;i<=n;i++) ans.push_back(c[i]);
	return ans;
}
