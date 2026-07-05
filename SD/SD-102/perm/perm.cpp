#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t){
	return;
}
int ans[N];
bool vis[N];
vector<int>res;
vector<int> perm(int n){//我这个策略处理不了不产生贡献的信息啊，冗余查询太多了。 
	int l=1,r=n;
	while(l<r){
		int mid=(l+r)>>1;
		if(!query(l,mid)) l=mid+1;
		else r=mid;
	}
	int pos=l,last=1;
	ans[pos]=0;
	for(int l=pos,r=pos;1<=l||r<=n;){
		if(1<=l-1&&r+1<=n){
			int d=query(l-1,r+1)-last;
			if(d>=2){
				if(query(l-1,r)==last){
					ans[r+1]=last;
					ans[l-1]=last+1;
				}
				else{
					ans[l-1]=last;
					ans[r+1]=last+1;
				}
				vis[last]=true;
				vis[last+1]=true;
			}
			else if(d==1){
				if(query(l-1,r)==last) ans[r+1]=last;
				else ans[l-1]=last;
				vis[last]=true;
			}
			last+=d;
			l--;r++;
		}
		else if(1<=l-1){
			for(int s=l-1;1<=s;s--){
				int d=query(s,n)-last;
				if(d){
					ans[s]=last;
					vis[last]=true;
				}
				last+=d;
			}
			break;
		}
		else{
			for(int s=r+1;s<=n;s++){
				int d=query(1,s)-last;
				if(d){
					ans[s]=last;
					vis[last]=true;
				}
				last+=d;
			}
			break;
		}
	}
	for(int i=1,j=1;i<=n&&j<=n;i++){
		if(vis[i]) continue;
		while((ans[j]||j==pos)&&j<=n) j++;
		ans[j]=i;
	}
	for(int i=1;i<=n;i++) res.push_back(ans[i]);
	return res;
}
//g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
