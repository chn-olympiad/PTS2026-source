#include <bits/stdc++.h>
#include "perm.h"
using Vint=std::vector<int>;
using Vp=std::vector<std::pair<int,int> >;
using pii=std::pair<int,int>;
int tag;
void init(int c,int t){
	if(c<=8)tag=1;
	else if(c<=10)tag=0;
	else tag=-1;
}
inline int dfs(int l,int r,int k){
	if(l==r)return l;
	int mid=(l+r)>>1;
	int L=query(l,mid),R=query(mid+1,r);
	if(L!=k)return dfs(l,mid,k);
	else if(R!=k)return dfs(mid+1,r,k);
	else return -1;
}
//inline Vp qy(const Vint &pos,int top){
//	Vint s=pos;Vp ans;
//	sort(s.begin(),s.end);
//	int last=0;
//	for(int x:s){
//		if(x==0)continue;
//		ans.emplace_back(last,x);
//		last=x+1;
//	}
//	return ans;
//}
inline Vint baoli(int n){
	Vint pos(n),ans(n);
	pos[0]=dfs(0,n-1,0);
	for(int i=pos[0];i>=0;--i){

	}
	for(int i=pos[0];i<n;++i){

	}
	for(int i=0;i<n;++i){
		ans[pos[i]]=i;
	}
//	for(int i=0;i<n;++i){
// 		for(int j=i+1;j<n;++j){
//			b[i][j]=query(i,j);
//		}
//	}
	return ans;
}
std::vector<int> perm(int n){
	Vint ans(n);int cnt=0;
	for(int &x:ans)x=cnt++;
	return ans;
//	if(tag==1)return baoli(n);
//	else if(tag==0)return tAA(n);
//	else {
//
//	}
}