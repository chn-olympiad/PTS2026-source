#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int N=3e4+10;

int cas;
bool vis[N];

void init(int c, int t) {
	--t,++t;
	if(c==1||c==2||c==3) cas=1;
	else if(c==4||c==5||c==6||c==7||c==8) cas=2;
	else if(c==9||c==10) cas=3;
	else if(c==11||c==12) cas=4;
	else cas=5;
    return;
}

vector<int> perm(int n) {
	vector<int> ans;
	for(int i=0;i<n;++i) ans.push_back(n),vis[i]=0;
	
	if(cas==1){
		int l=0,r=0,now=2;
		for(int i=0;i<n;++i){
			int q=query(i,i);
			if(q){
				l=r=i,ans[i]=0,vis[i]=1;
				break;
			}
		}
		for(int i=l-1;i>=0;--i){
			int q=query(i,l);
			if(q>1){
				l=i,ans[i]=1,vis[i]=1;
				break;
			}
		}
		if(l==r){
			for(int i=l+1;i<n;++i){
				int q=query(l,i);
				if(q>1){
					r=i,ans[i]=1,vis[i]=1;
					break;
				}
			}
		}
		while(now<n){
			int q1=query(l,r);
			if(q1>now){
				for(int i=l+1;i<r;++i){
					if(!vis[i]){
						ans[i]=now,vis[i]=1,++now;
						break;
					}
				}
			}else{
				bool check=0;
				for(int i=l-1;i>=0;--i){
					int q2=query(i,r);
					if(q2>now){
						ans[i]=now,vis[i]=1,l=i,++now,check=1;
						break;
					}
				}
				if(!check){
					for(int i=r+1;i<n;++i){
						int q2=query(l,i);
						if(q2>now){
							ans[i]=now,vis[i]=1,r=i,++now;
							break;
						}
					}
				}
			}
		}
	}
	
	else if(cas==2){
		int l=0,r=0,now=2;
		int l0=0,r0=n-1;
		while(l0<=r0){
			int mid=(l+r)>>1;
			int q=query(l0,mid);
			if(q) l=mid,r=mid,r0=mid-1;
			else l0=mid+1;
		}
		ans[l]=0,vis[l]=1;
		int qq1=query(0,r);
		if(qq1>1){
			for(int i=l-1;i>=0;--i){
				int q1=query(i,r);
				if(q1>1){
					ans[i]=1,vis[i]=1,l=i;
					break;
				}
			}
		}else{
			for(int i=r+1;i<n;++i){
				int q1=query(l,i);
				if(q1>1){
					ans[i]=1,vis[i]=1,r=i;
					break;
				}
			}
		}
		while(now<n){
			int q1=query(l,r);
			if(q1>now){
				for(int i=l+1;i<r;++i){
					if(!vis[i]){
						ans[i]=now,vis[i]=1,++now;
						break;
					}
				}
			}else{
				int q2=query(0,r);
				if(q2>now){
					for(int i=l-1;i>=0;--i){
						int q3=query(i,r);
						if(q3>now){
							ans[i]=now,vis[i]=1,l=i,++now;
							break;
						}
					}
				}else{
					for(int i=r+1;i<n;++i){
						int q3=query(l,i);
						if(q3>now){
							ans[i]=now,vis[i]=1,r=i,++now;
							break;
						}
					}
				}
			}
		}
	}
	
	else if(cas==3){
		ans[0]=0,vis[0]=1;
		int l=0,r=0,now=2,ll=1;
		for(int i=r+1;i<n;++i){
			int q=query(l,i);
			if(q){
				ans[i]=1,vis[i]=1,r=i;
				break;
			}
		}
		while(cas<n){
			int q1=0;
			if(ll!=r) q1=query(l,r);
			if(q1>now){
				for(int i=ll;i<r;++i){
					if(!vis[i]){
						ans[i]=now,vis[i]=1,++now,++ll;
						break;
					}
					++ll;
				}
			}else{
				for(int i=r+1;i<n;++i){
					int q2=query(l,i);
					if(q2>now){
						ans[i]=now,vis[i]=1,r=i,++now;
						break;
					}
				}
			}
		}
	}
	
	else if(cas==4){
		int l=0,r=0,now=1;
		for(int i=0;i<n;++i){
			int x=query(i,i);
			if(x){
				l=i,r=l,ans[l]=0;
				break;
			}
		}
		while(now<n){
			int q1=query(l-1,r);
			if(q1==now) --l,ans[l]=now,++now;
			else ++r,ans[r]=now,++now;
		}
	}
	
	else{
		int l=0,r=0,now=2;
		int l0=0,r0=n-1;
		while(l0<=r0){
			int mid=(l+r)>>1;
			int q=query(l0,mid);
			if(q) l=mid,r=mid,r0=mid-1;
			else l0=mid+1;
		}
		ans[l]=0,vis[l]=1;
		int qq1=query(0,r);
		if(qq1>1){
			for(int i=l-1;i>=0;--i){
				int q1=query(i,r);
				if(q1>1){
					ans[i]=1,vis[i]=1,l=i;
					break;
				}
			}
		}else{
			for(int i=r+1;i<n;++i){
				int q1=query(l,i);
				if(q1>1){
					ans[i]=1,vis[i]=1,r=i;
					break;
				}
			}
		}
		while(now<n){
			int q1=query(l,r);
			if(q1>now){
				for(int i=l+1;i<r;++i){
					if(!vis[i]){
						ans[i]=now,vis[i]=1,++now;
						break;
					}
				}
			}else{
				int q2=query(0,r);
				if(q2>now){
					for(int i=l-1;i>=0;--i){
						int q3=query(i,r);
						if(q3>now){
							ans[i]=now,vis[i]=1,l=i,++now;
							break;
						}
					}
				}else{
					for(int i=r+1;i<n;++i){
						int q3=query(l,i);
						if(q3>now){
							ans[i]=now,vis[i]=1,r=i,++now;
							break;
						}
					}
				}
			}
		}
	}
	
	return ans;
}
