#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=200010;
int s,st,p,l,r;
int a[N];
vector<int> as;
int query(int l,int r);
void fil(int x,int y,int l,int r){
	for(int i=l;i<=r&&x<=y;i++){
		if(a[i]==-1)a[i]=x,x++;
	}
} 
void solve(int l,int r){
	if(l==r){
		p=l,a[l]=0;
		return ;
	} 
	int mid=(l+r)/2;
	s=query(l,mid);
	if(s>=1)solve(l,mid);
	else solve(mid+1,r);
}
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {//cout<<n<<endl;
	for(int i=0;i<n;i++)a[i]=-1;
	solve(0,n-1),l=r=p,st=1;//cout<<p<<" "<<query(p,p)<<endl;
	while(st<n){
		s=query(0,r);
		if(s>st){
			while(l){
				l--;
				s=query(l,r);
				if(s>st){
					a[l]=st;
					if(s!=st+1)fil(st+1,s-1,l,r);
					st=s;
					break;
				}
			} 
		}else{
			while(r<n-1){
				r++;
				s=query(l,r);
				if(s>st){
					a[r]=st;
					if(s!=st+1)fil(st+1,s-1,l,r);
					st=s;
					break;
				}
			}
		}
//		cout<<st<<' '<<l<<' '<<r<<endl;
	}
	as.clear();
	for(int i=0;i<n;i++){
		as.push_back(a[i]);
//		cout<<a[i]<<' ';
	}//cout<<endl;
	return as;
}
