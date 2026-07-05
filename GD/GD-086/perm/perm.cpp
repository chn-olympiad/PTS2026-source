#include "perm.h"
#include<bits/stdc++.h>
const int N=3e4+100;
void init(int c,int t){
    return ; 
}
int a[N],vis[N],st[N];
struct node{
	int id,v;
}U[N];
bool cmp(node x,node y){
	return x.v<y.v;
}
std::vector<int>perm(int n){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	std::fill(a,a+n+1,0);
	std::fill(vis,vis+n+1,0);
	std::fill(st,st+n+1,0);
	std::vector<int>ans;
	int l=0,r=n-1,Ans=0;
	while(l<=r){
		int mid=(l+r)>>1;
		int res=query(l,mid);
		if(res)
			r=mid-1,Ans=mid;
		else
			l=mid+1;
	}
//	std::cout<<"0   "<<l<<" "<<r<<" "<<Ans<<"\n";
	a[Ans]=0,vis[Ans]=1;
	int L=Ans,R=Ans,cnt=0;
	for(int i=1;i<n;i++){
		int res=query(L,R);
		if(res>i||(L==0&&R==n-1)){
			U[++cnt]={L,i};
			st[L]=L;
			continue;
		}
		res=query(0,R);
		if(res>i){
			l=0,r=L-1,Ans=0;
			while(l<=r){
				int mid=(l+r)>>1;
				int res=query(mid,R);
				if(res>i)
					l=mid+1,Ans=mid;
				else
					r=mid-1;
			}
			L=Ans,a[Ans]=i,vis[Ans]=1;
		}
		else{
			l=r+1,r=n-1,Ans=r;
			while(l<=r){
				int mid=(l+r)>>1;
				int res=query(L,mid);
				if(res>i)
					r=mid-1,Ans=mid;
				else
					l=mid+1;
			}
			R=Ans,a[Ans]=i,vis[Ans]=1;
		}
//		std::cout<<i<<" "<<Ans<<" "<<L<<" "<<R<<"     in\n";
	}
	std::sort(U+1,U+cnt+1,cmp);
//	for(int i=1;i<=cnt;i++)
//		std::cout<<U[i].id<<" "<<U[i].v<<"\n";
	for(int i=1;i<=cnt;i++){
		int lst=U[i].id;
		for(int j=st[lst];j<n;j++){
			if(vis[j])
				continue;
			a[j]=U[i].v;
			st[lst]=j+1;
			vis[j]=1;
			break;
		}
	}
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
//		std::cout<<a[i]<<" ";
	}
//	std::cout<<"\n";
    return ans;
}
