#include<bits/stdc++.h>
#include "perm.h"
int r[105],a[105][105],ans[105],z[105][105];
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	memset(r,0,sizeof(r));
	memset(a,1,sizeof(a));
	memset(ans,-1,sizeof(ans));
	int l=0,ri=n-1;
	while(l<=ri){
		int mid=l+ri>>1;
		if(!query(l,mid))l=mid+1;
		else ri=mid-1;
	}
	ans[l]=0;
	z[l][l]=1;
	for(int i=l;i>=0;i--){
		if(i!=l){
			int d=query(i,l);
			z[i][l]=d;
			if(d!=z[i+1][l]){
				ans[i]=z[i+1][l];
				r[z[i+1][l]]=1;
				if(d==l-i+1){
					for(int j=i+1;j<=l;j++){
						for(int k=d;k<n;k++){
							a[j][d]=0;
						}
					}
				}
				else{
					for(int j=i+1;j<=l;j++){
						a[j][d]=0;
					}
				}
			}
			else{
				a[i][d]=0;
			}
		}
		for(int j=l+1;j<n;j++){
			int d=query(i,j);
			z[i][j]=d;
			if(d!=z[i][j-1]){
				ans[j]=z[i][j-1];
				r[z[i][j-1]]=1;
				if(d==j-i+1){
					for(int f=i;f<j;f++){
						for(int k=d;k<n;k++){
							a[f][k]=0;
						}
					}
				}
				else{
					for(int f=i;f<j;f++){
						a[f][d]=0;
					}
				}
			}
			else{
				a[j][d]=0;
			}
		}
	}
	std::vector<int> q(n);
	for(int i=0;i<n;i++){
		if(ans[i]!=-1){
			q[i]=ans[i];
		}
		else{
			for(int j=1;j<n;j++){
				if(r[j]==0&&a[i][j]==1){
					q[i]=j;
					r[j]=1;
					break;
				}
			}
		}
	}
	return q;
}
