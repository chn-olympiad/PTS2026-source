#include "perm.h"
#include <bits/stdc++.h>
void init(int c, int t) {
    return;	
}
struct l{
	int x,y;
};
bool cmp1(l x,l y){
	return x.y<y.y;
}
std::vector<int> perm(int n) {
	int b[30010],m,x=30010,y,k=0,j;
	bool a[30010];
	l q[30010];
	for(int i=0;i<n;++i){
		b[i]=-1;
		a[i]=0;
	}
	m=0;
	for(int i=n-2;i>=0;--i){
		y=query(0,i);
		if(y<x){
			x=y;
			b[i+1]=x;
			a[x]=1;
		}
		else{
			q[m].x=i+1;
			q[m++].y=x;
		}
		if(y==0){
			k=i;
			break;
		}
	}
	x=30010;
	for(int i=1;i<=k+1;++i){
		y=query(i,n-1);
		if(y<x){
			x=y;
			b[i-1]=x;
			a[x]=1;
		}
		else{
			q[m].x=i-1;
			q[m++].y=x;
		}
	}
	j=0;
	std::sort(q,q+m,cmp1);
	for(int i=0;i<n;++i)
		if(a[i]==0){
			b[q[j].x]=i;
			j++;
			if(j==m)
				break;
		}
	std::vector<int> e;
	e.clear();
	for(int i=0;i<n;++i)
		e.push_back(b[i]);
    return e;
}
