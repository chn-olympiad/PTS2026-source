#include "perm.h"
#include <bits/stdc++.h>
int mex1[105][105];
int cid;
void init(int c, int t) {
	cid=c;
}
int p[30005];
bool ok[30005];
int pre[30005],lst[30005];

std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	for(int i=0;i<n;i++){
		p[i]=0;
		ok[i]=0;
	}
	if(cid<=3){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				mex1[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			if(mex1[i][i]!=0){
				ans[i]=0;
				p[0]=i;
				ok[i]=1;
				break;
			}
		}
		int now=1,l=p[0],r=p[0];
		while(now<n){
			for(int i=l-1;i>=0;i--){
				if(mex1[i][r]>now){
					p[now]=i;
					ok[i]=1;
					ans[i]=now;
					for(int j=now+1;j<mex1[i][r];j++){
						for(int k=i+1;k<=r;k++){
							if(!ok[k]){
								ok[k]=1;
								p[j]=k;
								ans[k]=j;
								break;
							}
						}
					}
					now=mex1[i][r];
					l=i;
					break;
				}
			}
			for(int i=r+1;i<n;i++){
				if(mex1[l][i]>now){
					p[now]=i;
					ok[i]=1;
					ans[i]=now;
					for(int j=now+1;j<mex1[l][i];j++){
						for(int k=l;k<i;k++){
							if(!ok[k]){
								ok[k]=1;
								p[j]=k;
								ans[k]=j;
								break;
							}
						}
					}
					now=mex1[l][i];
					r=i;
					break;
				}
			}
		}
		return ans;
	}
	for(int i=0;i<n;i++){
		pre[i]=i-1;
		lst[i]=i+1;
	}
	int l=0,r=n-1;
	if(cid<9||cid>10){
		while(l<r){
			int mid=(l+r)/2;
			if(query(0,mid)>0)r=mid;
			else l=mid+1;
		}
	}
	p[0]=l;
	ok[l]=1;
	pre[lst[l]]=pre[l];
	lst[pre[l]]=lst[l];
	ans[l]=0;
	int now=1;
	l=p[0];r=p[0];
	if(11<=cid&&cid<=12){
		while(now<n){
			int x;
			if(l-1>=0){
				x=query(l-1,r);
				if(x>now){
					l--;
					p[now]=l;
					ans[l]=now;
					ok[l]=1;
				}
				else{
					r++;
					p[now]=r;
					ans[r]=now;
					ok[r]=1;
				}
				now++;
			}
			else{
				r++;
				p[now]=r;
				ans[r]=now;
				ok[r]=1;
				now++;
			}
		}
		return ans;
	}
	while(now<n){
		for(int i=l-1;i>=0;i--){
			int x=query(i,r);
			if(x>now){
				p[now]=i;
				ok[i]=1;
				pre[lst[i]]=pre[i];
				lst[pre[i]]=lst[i];
				ans[i]=now;
				int k=i;
				for(int j=now+1;j<x;j++){
					k=lst[k];
					ok[k]=1;
					p[j]=k;
					ans[k]=j;
					pre[lst[k]]=pre[k];
					lst[pre[k]]=lst[k];
				}
				now=x;
				l=i;
				break;
			}
		}
		for(int i=r+1;i<n;i++){
			int x=query(l,i);
			if(x>now){
				p[now]=i;
				ok[i]=1;
				pre[lst[i]]=pre[i];
				lst[pre[i]]=lst[i];
				ans[i]=now;
				int k=i;
				for(int j=now+1;j<x;j++){
					k=pre[k];
					ok[k]=1;
					p[j]=k;
					ans[k]=j;
					pre[lst[k]]=pre[k];
					lst[pre[k]]=lst[k];
				}
				now=x;
				r=i;
				break;
			}
		}
	}
	return ans;
}
