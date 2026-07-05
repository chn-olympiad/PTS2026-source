#include<bits/stdc++.h>
#include "perm.h"
int kkksc03;
void init(int c,int t){kkksc03=c;return ;}
std::vector<int> perm(int n){
	std::vector<int>l(n+5),r(n+5);
	for(int i=1;i<n;i++)l[i]=query(i+1-1,n-1);
	for(int i=2;i<=n;i++)r[i]=query(1-1,i-1-1);
	for(int i=1;i<=n;i++)l[i]++,r[i]++;
	l[0]=r[n+1]=n+1;
	l[n]=l[n+1]=r[1]=r[0]=1;
	int m=0;
	for(int i=1;i<=n;i++)if(l[i]==1){m=i;break;}
	std::vector<std::pair<int,int> >nd;//每个点至少要>什么
	std::vector<int>a(n+5);//已经确定的点
	a[m]=1;
	for(int i=1;i<m;i++)if(l[i]<l[i-1])a[i]=l[i];
	for(int i=m+1;i<=n;i++)if(r[i]<r[i+1])a[i]=r[i];
	std::vector<bool>v(n+5);
	for(int i=1;i<=n;i++)if(a[i])v[a[i]]=1;
	for(int i=1;i<=n;i++)if(!a[i])nd.push_back({std::max(l[i],r[i]),i});
	std::sort(nd.begin(),nd.end());
	int j=n;
	for(int i=(int)nd.size()-1;i>=0;i--){
		while(v[j])j--;
		v[j]=1;
		a[nd[i].second]=j;
	}
	std::vector<int>ret;
	for(int i=1;i<=n;i++)ret.push_back(a[i]-1);
	return ret;
}
