#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int id;
void init(int c,int t){
	id=c;
    return;
}
vector<int> perm(int n){
	vector<int> a(n,0);
    if(id>=9&&id<=10){
		vector<int> vis(n,0);
		vis[0]=1;
		int num=1,i=1,cnt,ind=1;
		while(i<n){
			cnt=query(0,i);
			while(cnt==num){
				cnt=query(0,++i);
			}
			a[i]=num;
			vis[i++]=1;
			for(int j=num+1;j<cnt;j++){
				while(vis[ind]) ind++;
				a[ind]=j;
				vis[ind++]=1;
			}
			num=cnt;
		}
		return a;
	}else if(id>=11&&id<=12){
		int ind=0,cnt=query(0,ind),num;
		while(cnt==0){
			cnt=query(0,++ind);
		}
		int l=ind-1,r=ind+1;
		for(int i=1;i<cnt;i++){
			a[l--]=i;
		}
		a[r++]=cnt;
		num=cnt;
		while(r<n){
			cnt=query(0,r-1);
			for(int i=num+1;i<cnt;i++){
				a[l--]=i;
			}
			a[r++]=cnt;
			num=cnt;
		}
		return a;
	}else{
//		vector<int> l(n,0);
//		vector<int> r(n,0);
		vector<int> vis(n,0);
		vector<int> nx(n),ls(n);
		for(int i=0;i+1<n;i++){
			nx[i]=i+1;
		}
		for(int i=1;i<n;i++){
			ls[i]=i-1;
		}
		nx[n-1]=ls[0]=-1;
		int L=0,R=n-1;
		while(L<R){
			int mid=L+R>>1;
			if(query(L,mid)){
				R=mid;
			}else{
				L=mid+1;
			}
		}
		vis[L]=1;
		if(ls[L]!=-1){
			nx[ls[L]]=nx[L];
		}
		if(nx[L]!=-1){
			ls[nx[L]]=ls[L];
		}
		for(int i=1;i<n;i++){
			int cnt=query(0,R),l,r;
			if(cnt<=i){
				l=L+1,r=n-1;
				while(l<r){
					int mid=l+r>>1;
					cnt=query(L,mid);
					if(cnt<=i){
						l=mid+1;
					}else{
						r=mid;
					}
				}
				a[l]=i;
				vis[l]=1;
				if(ls[l]!=-1){
					nx[ls[l]]=nx[l];
				}
				if(nx[l]!=-1){
					ls[nx[l]]=ls[l];
				}
				if(cnt<=i){
					cnt=query(L,l);
				}
				int ind=ls[l];
				for(int j=i+1;j<cnt;j++){
					a[ind]=j;
					vis[ind]=1;
					if(ls[ind]!=-1){
						nx[ls[ind]]=nx[ind];
					}
					if(nx[ind]!=-1){
						ls[nx[ind]]=ls[ind];
					}
					ind=ls[ind];
				}
				R=max(R,l);
			}else{
				l=0,r=R-1;
				while(l<r){
					int mid=l+r+1>>1;
					cnt=query(mid,R);
					if(cnt<=i){
						r=mid-1;
					}else{
						l=mid;
					}
				}
				a[l]=i;
				vis[l]=1;
				if(ls[l]!=-1){
					nx[ls[l]]=nx[l];
				}
				if(nx[l]!=-1){
					ls[nx[l]]=ls[l];
				}
				if(cnt<=i){
					cnt=query(l,R);
				}
				int ind=nx[l];
				for(int j=i+1;j<cnt;j++){
					a[ind]=j;
					vis[ind]=1;
					if(ls[ind]!=-1){
						nx[ls[ind]]=nx[ind];
					}
					if(nx[ind]!=-1){
						ls[nx[ind]]=ls[ind];
					}
					ind=nx[ind];
				}
				L=min(L,l);
			}
			if(cnt>i){
				i=cnt-1;
			}
		}
		return a;
	}
}
