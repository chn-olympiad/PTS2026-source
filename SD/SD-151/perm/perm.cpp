#include <bits/stdc++.h>
#include "perm.h"
std::vector<int>perm(int n){
	static int y;
	if(n==-2){
		y=0;std::vector<int>_;
		return _;
	}
	if(n==-1){
		y=1;std::vector<int>_;
		return _;
	}
	std::unordered_map<long long,int>mp;
	std::vector<int>vc(n);
	std::vector<int>vis(n);
	int l,r,k=0,mid,p,s;
	if((mp[0]=query(0,0))==1){
		s=l=r=0,k=1;
	}
	else{
		int L=1,R=n-1;
		while(L!=R){
			int mid=(L+R)/2;
			if((mp[L*n+mid]=query(L,mid))>=1)R=mid;
			else L=mid+1;
		}
		s=l=r=L,k=1;
	}
	vis[0]=1;
	while(k<n){
		if((mp.count(r)?mp[r]:(mp[r]=query(0,r)))>k){
			int L=0,R=l-1,val,x;
			if(y==1){
				while(L<=R){
					mid=(L+R)/2;
					val=query(mid,r);
					if(val>k)L=mid+1,p=mid,x=val;
					else R=mid-1;
				}
			}
			else{
				p=l;
				for(;;){
					--p;
					x=(mp.count(p*n+r)?mp[p*n+r]:(mp[p*n+r]=query(p,r)));
					if(x>k)break;
				}
			}
			
			vc[p]=k;vis[k]=1;
			for(int i=p+1,j=0;i<r;i++){
				if(vc[i]==0&&i!=s){
					while(vis[j]==1)++j;
					if(j>=x)break;
					vis[j]=1;vc[i]=j;
				}
			}
			l=p,k=x;
		}
		else{
			int L=r+1,R=n-1,val,x;
			if(y==1){
				p=r;
				for(;;){
					++p;
					x=(mp[l*n+p]?mp[l*n+p]:(mp[l*n+p]=query(l,p)));
					if(x>k)break;
				}
			}
			else{
				while(L<=R){
					mid=(L+R)/2;
					val=query(l,mid);
					if(val>k)R=mid-1,p=mid,x=val;
					else L=mid+1;
				}
			}
			vc[p]=k;vis[k]=1;
			for(int i=l+1,j=0;i<n;i++){
				if(vc[i]==0&&i!=s){
					while(vis[j]==1)++j;
					if(j>=x)break;
					vis[j]=1;vc[i]=j;
				}
			}
			r=p,k=x;
		}
	}
	for(int i=0,j=0;i<n;i++){
		if(vc[i]==0&&i!=s){
			while(vis[j]==1)++j;
			vis[j]=1;vc[i]=j;
		}
	}
	return vc;
}
void init(int c,int t){
	perm(-2);
	if(c==13||c==14)perm(-1);
	return;
}
