#include<bits/stdc++.h>
#include "perm.h"
int low[110][110],C;
void init(int c,int t){
	C=c;
}
std::vector<int> perm(int n){
	std::vector<int> ans(n,-1);
	if(C<=8){
		for(int l=0;l<=n-1;++l) for(int r=l;r<=n-1;++r) low[l][r]=-1;
		int l=0,r=n-1,res=-1;
		while(l<=r){
			int mid=(l+r)>>1;
			if(low[0][mid]==-1) low[0][mid]=query(0,mid);
			if(low[0][mid]!=0) res=mid,r=mid-1;
			else l=mid+1;
		}
		ans[res]=0; int L=res,R=res,now=1,tot=1; low[L][R]=1;
		std::queue<int> q;
		while(tot<n){
			if(low[0][R]==-1) low[0][R]=query(0,R);
			if(L!=0&&low[0][R]!=now){
				l=0,r=L-1; res=-1; int sum=0;
				while(l<=r){
					int mid=(l+r)>>1;
					if(low[mid][R]==-1) low[mid][R]=query(mid,R);
					if(low[mid][R]>now) res=mid,l=mid+1,sum=low[mid][R];
					else r=mid-1;
				}
				ans[res]=tot++; for(int i=L-1;i>res;--i) q.push(i);
				L=res; now=sum;
				while(tot<sum){
					int p=q.front(); q.pop();
					ans[p]=tot++;
				}
			}
			else{
				l=R+1,r=n-1; res=-1; int sum=0;
				while(l<=r){
					int mid=(l+r)>>1;
					if(low[L][mid]==-1) low[L][mid]=query(L,mid);
					if(low[L][mid]>now) res=mid,r=mid-1,sum=low[L][mid];
					else l=mid+1;
				}
				ans[res]=tot++; for(int i=R+1;i<res;++i) q.push(i);
				R=res; now=sum;
				while(tot<sum){
					int p=q.front(); q.pop();
					ans[p]=tot++;
				}
			}
		}
	}
	else if(C<=10){
		ans[0]=0; std::queue<int> q;
		int now=1;
		for(int i=1;i<=n-1;++i){
			int up=query(0,i);
			if(up==now) q.push(i);
			else{
				ans[i]=now;
				int tot=now+1;
				while(tot<up){
					int p=q.front(); q.pop();
					ans[p]=tot; tot++;
				}
				now=up;
			}
		}
	}
	else if(C<=12){
		int l=0,r=n-1,res=-1;
		while(l<=r){
			int mid=(l+r)>>1,now=query(0,mid);
			if(now) res=mid,r=mid-1;
			else l=mid+1;
		}
		int L=res,R=res,tot=1,now=1; ans[res]=0;
		while(tot<n){
			if(L==0){
				for(int i=R+1;i<=n-1;++i) ans[i]=tot++;
			}
			else{
				int up=query(L-1,R);
				if(up==now) ans[++R]=tot++;
				else ans[--L]=tot++;
				now=up;
			}
		}
	}
	else{
		int l=0,r=n-1,res=-1;
		while(l<=r){
			int mid=(l+r)>>1,now=query(0,mid);
			if(now) res=mid,r=mid-1;
			else l=mid+1;
		}
		ans[res]=0; int L=res,R=res,now=1,tot=1;
		std::queue<int> q;
		while(tot<n){
			if(L!=0&&query(0,R)!=now){
				l=0,r=L-1; res=-1; int sum=0;
				while(l<=r){
					int mid=(l+r)>>1,up=query(mid,R);
					if(up>now) res=mid,l=mid+1,sum=up;
					else r=mid-1;
				}
				ans[res]=tot++; for(int i=L-1;i>res;--i) q.push(i);
				L=res; now=sum;
				while(tot<sum){
					int p=q.front(); q.pop();
					ans[p]=tot++;
				}
			}
			else{
				l=R+1,r=n-1; res=-1; int sum=0;
				while(l<=r){
					int mid=(l+r)>>1,up=query(L,mid);
					if(up>now) res=mid,r=mid-1,sum=up;
					else l=mid+1;
				}
				ans[res]=tot++; for(int i=R+1;i<res;++i) q.push(i);
				R=res; now=sum;
				while(tot<sum){
					int p=q.front(); q.pop();
					ans[p]=tot++;
				}
			}
		}
	}
	return ans;
}