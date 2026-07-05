#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
int l,r,n;
bool f=0;
void init(int c, int t) {
	C=c,T=t;
    return;
}
int find(int x,std::vector<int> &a){
	int y;
	if(l!=r&&!f){
		y=query(l,r);
		if(y>x){
			f=1;
			for(int i=l+1,j=x;i<r&&j<y;i++)a[i]=j++;
			return y;
		}
	}
	else f=0;
	if(l>0){
		y=query(0,r);
		if(y>x){
			int dl=0,dr=l;
			while(dl+1<dr){
				int mid=(dl+dr)>>1;
				int z=query(mid,dr);
				if(z>x)dl=mid;
				else dr=mid-1;
			}
			l=min(l,dl),r=max(r,dl);
			a[dl]=x;
			return x+1;
		}
	}
	int dl=r+1,dr=n-1;
	while(dl<dr){
		int mid=(dl+dr)>>1;
		int z=query(mid,dr);
		if(z>x)dr=mid;
		else dl=mid+1;
	}
	l=min(l,dr),r=max(r,dr);
	a[dr]=x;
	return x+1;
}
std::vector<int> perm(int nn) {
	std::vector<int> a(n,-1);
	n=nn;
	l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		int x=query(0,mid);
		if(x>0)r=mid;
		else l=mid+1;
	}
	l=r;
	a[r]=0;
	for(int i=1;i<n&&(l>0||r<n-1);)i=find(i,a);
    return a;
}
