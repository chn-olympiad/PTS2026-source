
#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	for(int i=0;i<n;i++){
		ans[i]=-1;
	}

		int l=0,r=n-1,mid;
		while(l<r){
			mid=(l+r)>>1;
			if(query(l,mid)!=0){
				r=mid;
			}
			else l=mid+1;
		}
		ans[l]=0;
		int now=1,maxn=1,unused=l+1;
		while(now<n){
			if(now<maxn){
				while(ans[unused]!=-1){
					unused++;
				}
				ans[unused]=now;
				unused++;
				now++;
				continue;
			}
			int res=query(0,r);
			if(res!=now){
				int l1=0,r1=l-1,anss;
				if(l-1==l1) maxn=res,anss=l1;
				while(l1<=r1){
					mid=(l1+r1)>>1;
					res=query(mid,r);
					if(res!=now){
						maxn=res;
						l1=mid+1;
						anss=mid;
					}
					else{
						r1=mid-1;
					}
				}
				ans[anss]=now;
				l=anss;
				unused=l+1;
				
			}
			else{
				int l1=r+1,r1=n-1,anss;
				if(r+1==r1) maxn=query(l,n-1),anss=r1;
				while(l1<=r1){
					mid=(l1+r1)>>1;
					res=query(l,mid);
					if(res!=now){
						maxn=res;
						r1=mid-1;
						anss=mid;
					}
					else{
						l1=mid+1;
					}
				}
				ans[anss]=now;
				r=anss;
			}
			now++;
		}
	
    return ans;
}
