#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C,T;
void init(int c,int t){
	C=c,T=t;
	return;
}
std::vector<int> perm(int n){
	std::vector<int> a(n);
	int w,t,l,r,z,s,u,v,c,bz[30005];
	for(int i=0;i<=n;i++) a[i]=-1,bz[i]=0;
	l=0,r=n-1;
	while(l<=r){
		if(C>8&&C<=10){w=0;break;}
		int mid=(l+r)>>1;
		if(query(0,mid)) r=mid-1,w=mid;
		else l=mid+1;
	}
	l=r=w,t=bz[0]=1,a[w]=0,w=1;
	if(C>8&&C<=10){
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x>t){
				a[i]=t,bz[t]=1,t=x;
				for(int j=0;j<i;j++){
					if(a[j]>-1) continue;
					while(bz[w]&&w<x) w++;
					if(w==x) break;
					a[j]=w,bz[w]=1;
				}
			}
		}
		for(int i=0;i<n;i++){
			if(a[i]>-1) continue;
			while(bz[w]) w++;
			a[i]=w,bz[w]=1;
		}
		return a;
	}
	while(l>0||r<n-1){
		if(query(0,r)>t){
			u=0,z=-1,v=l-1;
			while(u<=v){
				int mid=(u+v)>>1;
				if(C>10&&C<13){
					z=l-1,c=query(l-1,r);
					break;
				}
				s=query(mid,r);
				if(s>t) u=mid+1,z=mid,c=s;
				else v=mid-1;
			}
			l=z;
		}
		else{
			u=r+1,v=n-1,z=-1;
			while(u<=v){
				int mid=(u+v)>>1;
				if(C>10&&C<13){
					z=r+1,c=query(l,r+1);
					break;
				}
				s=query(l,mid);
				if(s>t) v=mid-1,z=mid,c=s;
				else u=mid+1;
			}
			r=z;
		}
		a[z]=t,bz[t]=1,t=c;
		for(int i=l;i<=r;i++){
			if(a[i]>-1) continue;
			while(bz[w]&&w<t) w++;
			if(w==t) break;
			a[i]=w,bz[w]=1;
		}
	}
	t=1;
	for(int i=0;i<n;i++){
		if(a[i]>-1) continue;
		while(bz[t]) t++;
		a[i]=t,bz[t]=1;
	}
	return a;
}
/*
0 1
6
4 2 3 5 0 1
*/
