#include "perm.h"
#include <bits/stdc++.h>
std::vector<int> ve;
const int N=3e4+10,M=1010;
int a[N],pos[N],c[N],kkk[M][M],vis[N];
void init(int c, int t) {
    return;
}
int l,r;
void dfs(int num,int n){
	if(l==0 && r==n-1) return;
	if(kkk[l][r]>num){
		for(int i=l+1;i<r;i++){
			if(num==kkk[l][r]) break;
			if(!vis[i]){
				vis[i]=1;
				c[i]=num++;
			}
		}
		dfs(num,n);
	}
	else{
		for(int j=l-1;j>=0;j--){
			if(kkk[j][r]>num){
				l=j;
				c[j]=num++;
				vis[j]=1;
				for(int i=l+1;i<r;i++){
					if(num==kkk[l][r]) break;
					if(!vis[i]){
						vis[i]=1;
						c[i]=num++;
					}
				}
				dfs(num,n);
				return;
			}
		}
		for(int j=r+1;j<=n-1;j++){
			if(kkk[l][j]>num){
				r=j;
				c[j]=num++;
				vis[j]=1;
				for(int i=l+1;i<r;i++){
					if(num==kkk[l][r]) break;
					if(!vis[i]){
						vis[i]=1;
						c[i]=num++;
					}
				}
				dfs(num,n);
				return;
			}
		}
	}
}
std::vector<int> perm(int n) {
	memset(c,0,sizeof(c));
	memset(vis,0,sizeof(vis));
	memset(kkk,0,sizeof(kkk));
	ve.clear();
	if(query(0,0)==0){
		for(int i=0;i<=n-1;i++){
			for(int j=i;j<=n-1;j++){
				kkk[i][j]=query(i,j);
			}
		}
		for(int i=0;i<=n-1;i++){
			if(kkk[i][i]==1){
				l=r=i;
				vis[i]=1;
				dfs(1,n);
			}
		}
	}
	else{
		for(int i=0;i<n-1;i++)
			a[i]=query(0,i);
		int l=1,r=0,num=0;
	    for(int i=1;i<n-1;i++){
 		   	if(a[i]==a[i-1]){
	  	  		pos[++r]=i;
	   	 		continue;
			}
	   	 	c[i]=++num;
    		for(int j=l;j<=l+a[i]-a[i-1]-2;j++)
   	 		c[pos[j]]=++num;
			l=l+a[i]-a[i-1]-1;
		}
		c[0]=0;
		c[n-1]=++num;
		for(int i=1;i<n-1;i++)
			if(c[i]==0) c[i]=++num;
	}
	
	for(int i=0;i<n;i++)
		ve.push_back(c[i]);
//	for(int i=0;i<ve.size();i++){
//		std::cout<<ve[i]<<" ";
//	}
    return ve;
}
