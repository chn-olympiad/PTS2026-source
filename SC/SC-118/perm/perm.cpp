#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c, int t){
	
}
vector<int> perm(int n){
	vector<int>f;
	int a[N]={0},vis[N]={0};
	int nx=n,p;
	for(int i=1;i<=n;i++){
		a[i]=-1;
	}
	for(int i=2;i<=n;i++){
		int x=query(i-1,n-1);
		if(x!=nx){
			a[i-1]=x;
			vis[x]=i-1;
			nx=x;
		}
		if(x==0){
			p=i-1;
			nx=n;
			for(int j=n-1;j>=p;j--){
				x=query(0,j-1);
				if(x!=nx){
					a[j+1]=x;
					vis[x]=j+1; 
					nx=x;
				}
			}
			break;
		}
	}
	for(int i=0;i<n;i++){
		if(!vis[i]){
			f.push_back(i);
		}
	}
	for(int i=1,j=0;i<n;i++){
		if(vis[i]){
			if(vis[i]<p){
				for(int k=vis[i]+1;k<=n&&a[k]==-1;k++){
					a[k]=f[j++];
				}	
			}
			else{
				for(int k=vis[i]-1;k&&a[k]==-1;k--){
					a[k]=f[j++];
				}
			}
		}
	}
	vector<int>v;
	for(int i=1;i<=n;i++){
		v.push_back(a[i]);
	}
	return v;
}