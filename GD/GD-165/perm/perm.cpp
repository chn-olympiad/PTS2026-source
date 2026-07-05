#include "perm.h"

void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans(n);
	int i,ret,po,cur,vis[n+10]={0};
	cur=n,po=n-1;
	for(i=1;i<=n-1;++i){
		ret=query(i,n-1);
		if(ret<cur){
			cur=ret;
			ans[i-1]=ret;
			vis[ret]=1;
			if(cur==0){
				po=i-1;
				break;
			}
		}else ans[i-1]=n;
	}
	if(po==n-1) ans[n-1]=0;
	cur=n;
	for(i=n-2;i>=po;--i){
		ret=query(0,i);
		if(ret<cur){
			cur=ret;
			ans[i+1]=ret;
			vis[ret]=1;
		}else ans[i+1]=n;
	}
	ret=1;
	for(i=po-1;i>=0;--i){
		if(ans[i]!=n){
			ret=std::max(ret,ans[i]+1);
			cur=i+1;
			while(ans[cur]==n){
				while(vis[ret]) ++ret;
				vis[ret]=1;
				ans[cur++]=ret;
			}
		}
	}
	ret=1;
	for(i=po+1;i<n;++i){
		if(ans[i]!=n){
			ret=std::max(ret,ans[i]+1);
			cur=i-1;
			while(ans[cur]==n){
				while(vis[ret]) ++ret;
				vis[ret]=1;
				ans[cur--]=ret;
			}
		}
	}
    return ans;
}
