#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t);
int query(int l, int r);
int a[30005],q[30005];
bool vis[30005];
std::vector<int> perm(int n){
	memset(a,-1,sizeof a);
	memset(vis,0,sizeof vis);
	int L=0,R=0,K=1,cnt=0;
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)>>1;
		if(query(l,mid)>0)
			r=mid;
		else
			l=mid+1;
		if(l==r-1){
			if(query(r,R)!=K){
				l=r; 
			}else{
				r=l;
			}
		}
	}
	L=l;
	R=l;
	a[l]=0;
	vis[0]=1;
	while(K<n){
		if(L==1&&R==n)
			break;
		if(L!=1&&R!=n){
			if(query(L-1,R)!=K){
				vis[K]=1;
				a[L-1]=K;
				K=K+1; 
				L=L-1;
			}else if(query(L,R+1)!=K){
				vis[K]=1;
				a[R+1]=K;
				K=K+1;
				R=R+1;
			}else if(query(1,R)!=K){//KÔÚ1µ½L-1
				int l=1,r=L-1;
				while(l<r){
					int mid=l+r>>1;
					if(query(mid,R)!=K){
						l=mid; 
					}else{
						r=mid-1;
					}
					if(l==r-1){
						if(query(r,R)!=K){
							l=r; 
						}else{
							r=l;
						}
					}
				}
				int t=query(l,R);
				int cnt=L-1; 
				for(int i=K+1;i<t;i++){
					a[cnt]=i;
					vis[i]=1;
					cnt--;
				}
				vis[K]=1;
				a[l]=K;
				K=t; 
				L=l;
			}else{
				int l=R+1,r=n;
				while(l<r){
					int mid=l+r>>1;
					if(query(L,mid)!=K){
						r=mid;
					}else
						l=mid+1;
					if(l==r-1){
						if(query(r,R)!=K){
							l=r; 
						}else{
							r=l;
						}
					}
				}
				int t=query(L,l);
				int cnt=R+1; 
				for(int i=K+1;i<t;i++){
					a[cnt]=i;
					vis[i]=1;
					cnt++;
				}
				vis[K]=1;
				a[l]=K;
				K=t;
				R=l;
			}
		}else if(L==1){
			if(query(L,R+1)!=K){
				vis[K]=1;
				a[R+1]=K;
				K=K+1;
				R=R+1;
			}else{
				int l=R+1,r=n;
				while(l<r){
					int mid=l+r>>1;
					if(query(L,mid)!=K){
						r=mid;
					}else
						l=mid+1;
					if(l==r-1){
						if(query(r,R)!=K){
							l=r; 
						}else{
							r=l;
						}
					}
				}
				int t=query(L,l);
				int cnt=R+1; 
				for(int i=K+1;i<t;i++){
					a[cnt]=i;
					vis[i]=1;
					cnt++;
				}
				vis[K]=1;
				a[l]=K;
				K=t;
				R=l;
			}
		}else{
			if(query(L-1,R)!=K){
				vis[K]=1;
				a[L-1]=K;
				K=K+1; 
				L=L-1;
			}else{
				int l=1,r=L-1;
				while(l<r){
					int mid=l+r>>1;
					if(query(mid,R)!=K){
						l=mid; 
					}else{
						r=mid-1;
					}
					if(l==r-1){
						if(query(r,R)!=K){
							l=r; 
						}else{
							r=l;
						}
					}
				}
				int t=query(l,R);
				int cnt=L-1; 
				for(int i=K+1;i<t;i++){
					a[cnt]=i;
					vis[i]=1;
					cnt--;
				}
				vis[K]=1;
				a[l]=K;
				K=t; 
				L=l;
			}
		}
	}
	for(int i=0;i<n;i++){
		if(!vis[i])
			q[++cnt]=i;
	}
	for(int i=1;i<=n;i++)
		if(a[i]==-1){
			a[i]=q[cnt];
			cnt--;
		}
	vector<int>t;
	for(int i=1;i<=n;i++)
		t.push_back(a[i]);
	return t;
}
