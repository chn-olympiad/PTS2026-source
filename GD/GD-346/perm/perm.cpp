#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t){}
int vis[N];
vector<int> perm(int n){
	vector<int>ans(n);
	for(int i=0;i<n;i++)
		ans[i]=-1,vis[i]=0;
	int x=n-1;
	for(int i=1,pre=-1,opt;i<n;i++,pre=opt){
		opt=query(i,n-1);
		if(opt!=pre)ans[i-1]=opt,vis[opt]=1;
		if(opt==0){x=i-1;break;}
	}
	for(int i=n-2,pre=-1,opt;i<n;i++,pre=opt){
		opt=query(0,i);
		if(opt!=pre)ans[i+1]=opt,vis[opt]=1;
		if(opt==0){x=i-1;break;}
		if(i==x)break;
	}
	for(int i=0,id=0;i<n;i++){
		while(vis[id])id++;
		if(ans[i]==-1)ans[i]=id,id++;
	}
	return ans;
}