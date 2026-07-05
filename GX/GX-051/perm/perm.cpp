#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c_,t_,n_;
int a[10005];
bool vis[10005];
int p[10005];
void init(int c,int t){
	c_=c;
	t_=t;
	return;
}
void dfs(int l,int r,int num,bool p){
	///if(r<l)return;
    ///if(r==0)return;
    ///if(l==n_-1)return;
	if(!p){
		int x=0,l_=l,r_=r;
		
		while(l_<r_){
			///cout<<l_<<" "<<r_<<endl;
			///cout<<x<<endl;
			int mid=(l_+r_)/2;
			x=query(0,mid);
			if(x==num)l_=mid+1;
			else r_=mid;
			
		}
		///cout<<r_<<endl;
		a[r_]=num;
		vis[num]=1;
		if(r_==n_-1)return;
		if(r_==n_-2){int y=query(0,n_-2);a[r_+1]=y;vis[y]=1;}
		else dfs(r_+1,n_-1,x,0);
	}else{
		int x,l_=l,r_=r;
		///cout<<num<<endl;
		while(l_<r_){
			///cout<<l_<<" "<<r_<<endl;
			
			int mid=(l_+r_)/2;
			x=query(mid,n_-1);
			///cout<<x<<endl;
			if(x==num)r_=mid-1;
			else l_=mid+1;
		}
		a[r_]=num;
		vis[num]=1;
		if(r_==0)return;
		if(r_-1==0){int y=query(1,n_-1);a[0]=y;vis[y]=1;}
		else dfs(0,r_-1,x,1);
	}
}

vector<int> perm(int n){
	for(int i=0;i<=n-1;i++)vis[i]=0,a[i]=0,p[i]=0;
	n_=n;
	vector<int> q(n_);
	int x=0,l_=0,r_=n-1;
	while(l_<r_){
		///cout<<l_<<" "<<r_<<endl;
		///cout<<x<<endl;
		int mid=(l_+r_)/2;
		x=query(0,mid);
		if(x==0)l_=mid+1;
		else r_=mid;	
	}
	a[r_]=0;
	vis[0]=1;
	if(r_!=n-1){
	if(r_==n-2){int y=query(0,n-2);a[n-1]=y;vis[y]=1;}
	else dfs(r_+1,n-1,x,0);
	}
	if(r_!=0){
		if(r_==1){int y=query(1,n-1);a[0]=y;vis[y]=1;}
		else dfs(0,r_-1,query(r_,n-1),1);
	}
	int cnt=0;
	for(int i=r_;i<=n-1;i++)if(a[i]!=0)p[++cnt]=a[i];
	int z=1,w=0;
	for(int i=r_+1;i<=n-1;i++){
		if(a[i]==0){
			while(1){
				if(!vis[w]&&w>p[z]){
					vis[w]=1;
					a[i]=w;
					z++;
					break;
				}
				w++;
			}
		}else z++;
	}
	cnt=0;
	for(int i=r_-1;i>=0;i--)if(a[i]!=0)p[++cnt]=a[i];
	z=1,w=0;
	for(int i=r_-1;i>=0;i--){
		if(a[i]==0){
			while(1){
				if(!vis[w]&&w>p[z]){
					vis[w]=1;
					a[i]=w;
					break;
				}
				w++;
			}
		}else z++;
	}
	for(int i=0;i<=n-1;i++)q[i]=a[i];
	///for(int i=0;i<=n-1;i++)cout<<a[i]<<" ";
	///cout<<endl;
    return q;
}
