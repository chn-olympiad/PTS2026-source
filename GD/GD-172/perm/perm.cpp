#include "perm.h"
#include <bits/stdc++.h>
#define N 30005
void init(int c, int t) {
    return;
}
int fa[N],a[N],b[N];
int find(int i){
	return (fa[i]==-1?i:fa[i]=find(fa[i]));
}
std::vector<int>e;
std::vector<int> perm(int n) {
    int id=n-1;
    e.resize(n);
    for(int i=0;i<n;i++) e[i]=-1;
    for(int i=0;i<=n;i++) a[i]=b[i]=fa[i]=-1;
    a[n-1]=b[0]=n;
    while(id>0&&a[id]>0)
    	id--,a[id]=query(0,id);
    if(a[id]==0) id++;
    for(int i=1;i<=id;i++) b[i]=query(i,n-1);
    int l=id,r=id;
    e[id]=0,fa[id]=id+1;
//    std::cout<<id<<'\n';
//    for(int i=0;i<n;i++) std::cout<<a[i]<<" "; std::cout<<'\n';
//    for(int i=0;i<n;i++) std::cout<<b[i]<<" "; std::cout<<'\n';
    for(int i=1;i<n;i++){
    	while(l>0&&b[l-1]==i) l--;
    	while(r<n-1&&a[r+1]==i) r++;
		if(b[l]==i&&(l>0&&b[l-1]>=i)) l--;
		else if(a[r]==i&&(r<n-1&&a[r+1]>=i)) r++;
    	if(e[l]==-1) e[l]=i,fa[find(l)]=l+1;
    	else if(e[r]==-1) e[r]=i,fa[find(r)]=r+1;
    	else {
    		int j=find(l);
    		e[j]=i;
    		fa[j]=j+1;
		}
//		std::cout<<i<<" "<<l<<' '<<r<<'\n';
	}
//	for(int i=0;i<n;i++) std::cout<<e[i]<<" "; std::cout<<'\n';
//	e[0]=4,e[1]=2,e[2]=5,e[3]=3,e[4]=0,e[5]=1;
    return e;
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
}
// g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
