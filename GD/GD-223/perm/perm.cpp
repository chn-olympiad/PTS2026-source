#include<bits/stdc++.h>
#include "perm.h"
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	int a[n],fg[n],tot=0,ct=0;
	for(int i=0;i<n;i++)a[i]=fg[i]=-1;
	std::pair<int,int>pr[n];
	int cnt=n,l=0;
	for(int i=1;i<n;i++){
		int sum=query(i,n-1);
		if(sum==0){
			a[i-1]=0,fg[sum]=i-1,l=i-1;	
			break;
		}
		else if(sum<cnt)a[i-1]=sum,cnt=sum,fg[sum]=i-1;
		else{
			a[i-1]=-1;
			pr[++tot].first=cnt;
			pr[tot].second=i-1;	
		}
	}
	cnt=n;
	for(int j=n-2;j>=l;j--){
		int sum=query(0,j);
		if(sum<cnt)a[j+1]=sum,cnt=sum,fg[sum]=j+1;
		else a[j+1]=-1,pr[++tot].first=cnt,pr[tot].second=j+1;
	}
	sort(pr+1,pr+tot+1);
	for(int i=0;i<n;i++){
		if(fg[i]==-1){
			a[pr[++ct].second]=i;
		}
	}
	std::vector<int> uyi(n);
	for (int j = 0; j < n; j++) uyi[j]=a[j];
	return uyi;
}
