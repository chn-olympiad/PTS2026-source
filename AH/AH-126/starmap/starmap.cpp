#include<iostream>
#include<vector>
#include "starmap.h"
int C,T;
void init(int c,int t){
	C=c,T=t;
	return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	int a[550][550];
	int a1[550],b1[550],c1[550];
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++){
			a[i][j]=0;
		}
	}
	for(int i=1;i<=n;i++){
		a1[i]=0;
		b1[i]=0;
		c1[i]=0;
	}
	for(int i=1;i<=n;i++){
		a[u[i]][v[i]]=1;
		a[v[i]][u[i]]=1;
	}
	if(k==3){
		int f=1;
		int cnt=0;
		for(int i=1;i<=n;i++){
			if(f==0){
				break;
			}
			for(int j=i+1;j<=n;j++){
				if(f==0){
					break;
				}
				for(int k=j+1;k<=n;k++){
					int h=a[i][j]+a[i][k]+a[j][k];
					if(h<=1){
						cnt++;
						a1[cnt]=i;
						b1[cnt]=j;
						c1[cnt]=k;
						if(a[i][j]==0){
							a[i][j]=1;
						}
						else{
							a[i][j]=0;
						}
						if(a[i][k]==0){
							a[i][k]=1;
						}
						else{
							a[i][k]=0;
						}
						if(a[j][k]==0){
							a[j][k]=1;
						}
						else{
							a[j][k]=0;
						}
					}
					if(cnt==p){
						f=0;
						break;
					}
				}
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(a[i][j]==1){
					ans++;	
				}
			}
		}
		report(ans);
		for(int i=1;i<+cnt;i++){
			invert(std::vector<int>{a1[i],b1[i],c1[i]});
		}
	}	
}
