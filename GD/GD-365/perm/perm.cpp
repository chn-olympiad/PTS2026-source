#include "perm.h"

void init(int c,int t) {
	return ;
}
std::vector<int> perm(int n) {
	int L,R;
	int t[1000000];
	for(int i=1;i<=n;i++)
		t[i]=-1;
	int l=1,r=n;
	while(l<=r) {
		int mid=(l+r)/2;
		if(query(0,mid-1))r=mid-1;
		else l=mid+1;
	}
	L=R=r;
	t[r]=0;
	while(!(L==1 && R==n)) {
		int x=1000000,y=1000000;
		if(L!=1)x=query(L-1,n-1);
		if(R!=n)y=query(0,R-1);
		int rt=std::min(x,y),lt=std::max(t[L],t[R]);
		lt++,rt--;
		for(int i=L+1;i<R;i++) 
			if(t[i]==-1)t[i]=lt++;
		
		if(x<y) {
			l=1,r=L-1;
			while(l<=r) {
				int mid=(l+r)/2;
				if(query(mid-1,r-1)==x)l=mid+1;
				else r=mid-1;
			}
			t[r]=x,L=r;
		}
		else {
			l=R+1,r=n;
			while(l<=r) {
				int mid=(l+r)/2;
				if(query(l-1,mid-1)==y)r=mid-1;
				else l=mid+1;
			}
			t[r]=y,R=r;
		}
	}
	
	std::vector<int> ans;
	int mx=std::max(t[1],t[n])+1;
	for(int i=1;i<=n;i++) 
		if(t[i]==-1)t[i]=mx++;
	for(int i=1;i<=n;i++)
		ans.push_back(t[i]);
	return ans;
}

