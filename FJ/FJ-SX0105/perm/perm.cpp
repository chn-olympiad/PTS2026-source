#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=30005;
struct point{
	int d,v;
};
vector<point> qq[N];
int e;
bool f[N];
void init(int c, int t) {
	if(c>8&&c<11){
		e=1;
	}
    return;
}
int isqed(int a,int b){
	for(point w:qq[a]){
		if(w.d==b)return w.v;
	}
	return -1;
}
void flood(int x,int y,int d,vector<int> &pp){
	int q=1;
	for(int i=x;i<=y;i++){
		if(pp[i]==-1){
			while(f[q])q++;
			if(q>=d)break;
			pp[i]=q;
			f[q++]=true;
		}
	}
}
vector<int> perm(int n) {
	vector<int> pp;
    for(int i=0;i<n;i++){
		f[i]=false;
		pp.push_back(-1);
	}
    int l,r;
    if(e==0){
		l=0,r=n-1;
		while(l<r){
			int mid=(l+r)/2;
			int x=query(l,mid);
			qq[l].push_back((point){mid,x});
			if(x>0){
				r=mid;
			}
			else{
				l=mid+1;
			}
		}
		pp[l]=0;
	}
	if(e==1){
		l=0;
		pp[0]=0;
	}
	int a=l,b=l,k=1;
	while(k<=n-1){
		int x=0,l,r;
		if(a!=0){
			int w=isqed(0,b);
			if(w!=-1)x=w;
			else{
				x=query(0,b);
				qq[0].push_back((point){b,x});
			}
		}
		if(x>k){
			l=0,r=a-1;
			while(l<r){
				int mid=(l+r)/2;
				int w=isqed(mid+1,b);
				if(w!=-1)x=w;
				else{
					x=query(mid+1,b);
					qq[mid+1].push_back((point){b,x});
				}
				if(x>k){
					l=mid+1;
				}
				else{
					r=mid;
				}
			}
		}
		else if(b!=n-1){
			l=b+1,r=n-1;
			if(l==r)x++;
			while(l<r){
				int mid=(l+r)/2;
				int w=isqed(a,mid);
				if(w!=-1)x=w;
				else{
					x=query(a,mid);
					qq[a].push_back((point){mid,x});
				}
				if(x>k)r=mid;
				else l=mid+1;
			}
		}
		else{
			break;
		}
		f[k]=true;
		pp[l]=k;
		if(l<a)a=l;
		if(l>b)b=l;
		
		int w=isqed(a,b);
		if(w!=-1){
			k=w;
		}
		else{
			k=query(a,b);
			point o={b,k};
			qq[a].push_back(o);
		}
		flood(a,b,k,pp);
	}
	int q=1;
	for(int i=0;i<n;i++){
		if(pp[i]==-1){
			while(f[q])q++;
			pp[i]=q++;
		}
	}
    return pp;
}
