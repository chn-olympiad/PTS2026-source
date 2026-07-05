#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+100;
int a[N],c,t,n;
bool vis[N],f[N];
vector<int> G;
vector<int> perm(int n) {
	int be=0;
    for(int i=1;i<=n&&vis[0]==0;i++){
    	if(query(i-1,i)==1)a[i]=0,be=i,vis[0]=1,f[i]=0;
	}
	a[1]=query(1,n-1);vis[a[1]]=1;f[1]=0;
	a[n-1]=query(0,n-2);vis[a[n-1]]=1;f[n-1]=0;
//	for(int i=be-1;i>=0&&vis[1]==0;i--){
//		if(query(i,be)!=1)vis[1]=1,a[i]=1;
//	}
//	for(int i=be+1;i<n&&vis[1]==0;i++){
//		if(query(be,i)!=1)vis[1]=1,a[i]=1;
//	}
	int b=0,c=0;;
	for(int i=be;i>=0;i--){
		b=1;
		for(int j=be;j<n;j++){
			c=b,b=query(i,j);
			if(c==b-1&&vis[b-1]==0)a[j]=b-1,vis[b-1]=1,f[j]=1;
			else if(c!=b-1&&c!=b){
				for(int k=i;k<=j;k++){
					for(int h=1;h<=b-1;h++){
						if(vis[h]==1&&f[k]==0);
						if(vis[h]==0&&f[k]==0)f[k]=1,vis[h]=1,k++;
						if(vis[h]==0&&f[k]==1)k++,h--;
					}
				}
			}
		}
	}
	for(int k=0;k<n;k++){
		for(int h=0;h<n;h++){
			if(vis[h]==1&&f[k]==0);
			if(vis[h]==0&&f[k]==0)f[k]=1,vis[h]=1,k++;
			if(vis[h]==0&&f[k]==1)k++,h--;
		}
	}
	for(int i=1;i<=n;i++){
		G.push_back(a[i]);
	}
	return G;
}
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	while(t--){
		perm(n);
	}
	return;
}
