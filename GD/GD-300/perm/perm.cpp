#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int zz;
struct aaa{
	int l,r;
}a[114514];
void init(int c,int t){
	return;
}
std::vector<int> perm(int n){
	std::vector<int> b(n);
	std::vector<int> left(n),right(n);
	for(int i=0;i<n;i++)b[i]=a[i].l=a[i].r=0;
	std::vector<int> q(n);
	for(int i=0;i<n;i++)q[i]=-1;
	q[0]=query(1,n-1);
	int x=q[0],y=q[0];
	b[x]=true;
	for(int i=2;i<n;i++){
		y=x;
		if(y==0){
			zz=i-2;
			break;
		}
		x=query(i,n-1);
		if(x<y){
			for(int j=x;j<y;j++){
				a[j].l=i;
			}
			q[i-1]=x;
			b[x]=true;
		}if(x==0){
			zz=i-1;
			break;
		}
	}
	q[n-1]=query(0,n-2);
	x=q[n-1],y=q[n-1];
	b[x]=true;
	for(int i=n-3;i>zz;i--){
		y=x;
		x=query(0,i);
		if(y==0)
			break;
		if(x<y){
			for(int j=x;j<y;j++){
				a[j].r=i;
			}
			q[i+1]=x;
			b[x]=true;
		}
		if(x==0){
			zz=i+1;
			break;
		}
	}
	int l=0,r=n-1;
	for(int i=0;i<n;i++){
		if(a[i].r==0){
			a[i].r=n-1;
		}
	}l=r=zz;
	for(int i=0;i<n;i++){
		if(!b[i]){
			if(l>=0)while(q[l]!=-1&&l>0)l--;
			if(r<n)while(q[r]!=-1&&r<n-1)r++;
			if(a[i].l<=l&&l<=a[i].r&&l>0){
				q[l]=i;
				l--;
			}else{
				q[r]=i;
				r++;
			}
		}
	}
	return q;
}
