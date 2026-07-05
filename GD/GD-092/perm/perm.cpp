#include"perm.h"
#include<bits/stdc++.h>

void init(int c, int t) {
    return;
}
std::map<std::pair<int,int>,int>mp;
int qq(int l,int r){
	int res;
	if(mp.count(std::make_pair(l,r)))res=mp[std::make_pair(l,r)];
	else res=query(l,r);
//	std::cerr<<'!'<<l<<' '<<r<<' '<<res<<'\n';
	return mp[std::make_pair(l,r)]=res;
}
std::vector<int> perm(int n) {
	mp.clear();
	std::vector<int>ans(n,0);
	std::vector<char>vis(n,0);
	ans[0]=qq(1,n-1);
	ans[n-1]=qq(0,n-2);
	vis[ans[0]]=vis[ans[n-1]]=true;
	int l=1,r=n-2,p=n-1,mn=std::max(ans[0],ans[n-1]);
	while(r-l>0){
//		std::cerr<<'!'<<l<<' '<<r<<'\n';
		while(vis[p])--p;
		if(ans[l-1]<ans[r+1]){
			int t=qq(l-1,r-1);
			if(t==std::min(mn,ans[r+1])){
				ans[r]=p;
				vis[p]=true;
			}
			else{
				ans[r]=t;
				vis[t]=true;
			}
			mn=std::min(mn,ans[r+1]);
			--r;
		}
		else{
			int t=qq(l+1,r+1);
			if(t==std::min(mn,ans[l-1])){
				ans[l]=p;
				vis[p]=true;
			}
			else{
				ans[l]=t;
				vis[t]=true;
			}
			mn=std::min(mn,ans[l-1]);
			++l;
		}
//		for(int i=0;i<n;++i)std::cerr<<ans[i]<<" \n"[i==n-1];
	}
	int res=0;
	for(int i=0;i<n;++i)res^=ans[i]^i;
	ans[l]=res;
	return ans;
}
