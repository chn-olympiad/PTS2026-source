#include "perm.h"
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e4+10;
int t,c;
int op[N],w[N];
inline void init(int a,int b){
	c=a,t=b;
}
inline vector<int> perm(int n){
	vector<int>a(n);
	if(query(0,0)==1){
		op[0]=1;
		a[0]=0;
		w[0]=0;
		for(int i=1;i<n;i++){
			op[i]=query(0,i);
			if(op[i]>op[i-1]){
				w[op[i-1]]=i;
				a[i]=op[i-1];
			}
		}
		for(int i=1;i<n;i++){
			if(!w[i]){
				for(int j=1;j<n;j++){
					if(!a[j]){
						a[j]=i;
						w[i]=j;
						break;
					}
				}
			}
		}
		return a;
	}else if(query(0,0)==n-1||query(n-1,n-1)==n-1){
		int l=0,r=n-1,mid;
		while(l<r){
			mid=(l+r)>>1;
			int u=query(l,mid);
			if(u>0){
				r=mid;
			}else{
				l=mid+1;
			}
		}
		w[0]=r;
		a[r]=0;
		l=w[0];
		r=w[0];
		int now=1;
		while(now<n){
			while(l>0&&query(--l,r)>now){
				a[l]=now;
				now++;
				if(l<=0){
					l--;
					break;
				}
			}l++;
			while(r<n-1&&query(l,++r)>now){
				a[r]=now;
				now++;
				if(r>=n-1){
					r++;
					break;
				}
			}r--;
		}
		return a;
	}else{
		int l=0,r=n-1,mid;
		while(l<r){
			mid=(l+r)>>1;
			int u=query(l,mid);
			if(u>0){
				r=mid;
			}else{
				l=mid+1;
			}
		}
		w[0]=r;
		a[r]=0;
		int mx=0,mi=n;
		for(int i=1;i<n;i++){
			mx=max(w[i-1],mx),mi=min(w[i-1],mi);
			if(query(min(w[i-1],w[i-2]),max(w[i-1],w[i-2]))>i){
				for(int j=mi+1;j<mx;j++){
					if(!a[j]){
						w[i]=j;
						a[j]=i;
						break;
					}
				}
				continue;
			}
				
		if(query(0,mx)>i){
				l=0,r=mx;
				while(l<=r){
					
					mid=(l+r)>>1;
					if(query(mid,mx)>i){
						l=mid+1;
					}else{
						r=mid-1;
					}
				}
				w[i]=r;
				a[r]=i;
				
			}else{
				l=mi,r=n-1;
				while(l<=r){
					mid=(l+r)>>1;
					if(query(mi,mid)>i){
						r=mid-1;
					}else{
						l=mid+1;
					}
				}
				w[i]=r;
				a[r]=i;
			}
		}
		return a;
	}
}
