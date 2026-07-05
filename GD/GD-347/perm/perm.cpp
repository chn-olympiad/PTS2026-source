#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int O_o=1,o_O=1,o_o=1,O_O=1;
void init(int C,int t){
	assert(O_o);
	assert(o_O);
	assert(o_o);
	assert(O_O);
}
vector<int>perm(int n){
	vector<int>ans(n,-1),L(n),R(n);
	int zero=0;
	for(int i=n-2;i>=0;i--){
		R[i+1]=query(0,i);
		if(R[i+1]==0){
			zero=i+1;break;
		}
	}
	ans[zero]=0;
	for(int i=1;i<=zero;i++){
		L[i-1]=query(i,n-1);
	}
	for(int i=0;i<zero;i++){
		if(i==0||L[i]!=L[i-1]){
			ans[i]=L[i];
		}
	}
	for(int i=n-1;i>zero;i--){
		if(i==n-1||R[i]!=R[i+1]){
			ans[i]=R[i];
		}
	}
	vector<tuple<int,int,int>>vec;
	for(int i=0;i<=n-1;i++){
		if(ans[i]==-1){
			int now=i;while(now+1<n&&ans[now+1]==-1)now++;
			int mx=0;
			if(i-1>=0)mx=max(mx,ans[i-1]);
			if(now+1<n)mx=max(mx,ans[now+1]);
			vec.push_back({i,now,mx});
			i=now;
		}
	}
	sort(vec.begin(),vec.end(),[](tuple<int,int,int>a,tuple<int,int,int>b){
		return get<2>(a)>get<2>(b);
	});
	vector<int>vis(n);
	for(int i=0;i<=n-1;i++)if(ans[i]!=-1)vis[ans[i]]=1;
	vector<int>can;
	for(int i=0;i<=n-1;i++)if(vis[i]==0)can.push_back(i);
	for(int x=0;x<(int)vec.size();x++){
		int l,r,mx;tie(l,r,mx)=vec[x];
		for(int i=l;i<=r;i++){
			ans[i]=can.back(),can.pop_back();
		}
	}
	return ans;
}
