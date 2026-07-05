#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<std::pair<int,int> > ve[30005];
std::vector<int> perm(int n) {
	int L=0x3f3f3f3f,R=0,pos0=0;
    std::vector<int> ans(n,-1);
    for(int i=0;i<=n;i++) ve[i].clear();
    for(int i=0;i<n;i++) if(query(i,i)==1) ans[i]=0,pos0=i,L=std::min(L,i),R=std::max(R,i);
    for(int i=pos0-1;i>=0;i--) {
    	if(query(i,pos0)>1){
    		ans[i]=1;
    		L=std::min(L,i),R=std::max(R,i);
    		break;
		}
	}
	for(int i=pos0+1;i<n;i++) {
    	if(query(pos0,i)>1){
    		ans[i]=1;
    		L=std::min(L,i),R=std::max(R,i);
    		break;
		}
	}
	for(int i=2;i<n;i++){
		if(query(L,R)>i){
			ve[L].push_back({-R,i});
			continue;
		}
		if(query(0,R)>i){
			int l=0,r=L-1,mid;
			while(l<r){
				mid=(l+r+1)/2;
				if(query(mid,R)>i) l=mid;
				else r=mid-1;
			}
			ans[l]=i;
			L=std::min(L,l),R=std::max(R,l);
			continue;
		}
		if(query(L,n-1)>i){
			int l=R+1,r=n-1,mid;
			while(l<r){
				mid=(l+r)/2;
				if(query(L,mid)>i) r=mid;
				else l=mid+1;
			}	
			ans[r]=i;
			L=std::min(L,r),R=std::max(R,r);
			continue;
		}
	}
	std::priority_queue<std::pair<int,int> > q;
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			ans[i]=q.top().second;
			q.pop();
			continue;
		}
		if(ve[i].size()) for(auto x:ve[i]) q.push(x);
	}
	return ans;
}
