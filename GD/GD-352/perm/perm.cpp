#include "perm.h"
using namespace std;
void init(int c,int t){
	return ;
}
pair<int,int> fd1(int l,int r,int X,int LR){
	while(l+1<r){
		int mid=l+r>>1;
		if(query(mid,LR)>X)l=mid;
		else r=mid-1;
	}
	int P=query(r,LR);
	if(P>X)return make_pair(r,P);
	return make_pair(l,query(l,LR));
}
pair<int,int> fd2(int l,int r,int X,int LR){
	while(l<r){
		int mid=l+r>>1;
		if(query(LR,mid)>X)r=mid;
		else l=mid+1;
	}
	return make_pair(l,query(LR,l));
}
vector<int> perm(int n){
	vector<int> ans(n),vis(n);
	for(int i=0;i<n;i++)ans[i]=-1,vis[i]=false;
	int l=0,r=n-1;
	while(l<r){
		int mid=l+r>>1;
		if(query(l,mid))r=mid;
		else l=mid+1;
	}
	r=l;ans[l]=0;vis[0]=true;
	int x=1;
	while(x<n){
		pair<int,int> y;
		if(l&&query(0,r)>x){
			y=fd1(0,l-1,x,r);
			l=y.first;
		}else{
			y=fd2(r+1,n-1,x,l);
			r=y.first;
		}
		vis[x]=true;ans[y.first]=x;
		for(int i=l,j=x+1;i<=r&&j<y.second;i++){
			while(j<y.second&&vis[j])j++;
			if(j>=y.second)break;
			if(ans[i]==-1)ans[i]=j,vis[j]=true;
		}
		x=y.second;
	}
	for(int i=0,j=0;i<n;i++){
		while(j<n&&vis[j])j++;
		if(ans[i]==-1)ans[i]=j,vis[j]=true;
	}
	return ans;
}
