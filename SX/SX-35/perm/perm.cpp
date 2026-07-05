#include "perm.h"
#include<bits/stdc++.h>
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int>ans(n);
	std::vector<std::pair<int,int> >tmp;
	bool vis[30005];
	std::map<int,int>pos;
	int pos0=n+1,k;
	for(int i=0;i<n;i++)vis[i]=0;
	for(int i=1;i<n;i++){
		k=query(i,n-1);
		if(!pos.count(k)){
			pos[k]=i-1;
			ans[i-1]=k;
			vis[i-1]=1;
		}
		if(k==0){
			pos0=i-1;
			break;
		}
		if(i==n-1&&pos0==n+1)pos0=n-1;
	}
	for(int i=n-2;i>=pos0;i--){
		k=query(0,i);
		if(!pos.count(k)){
			pos[k]=i+1;
			ans[i+1]=k;
			vis[i+1]=1;
		}
	}
	int v,t;
	for(auto it:pos){
  		int vl=it.first,p=it.second;
  		tmp.push_back({vl,p});
	}
	int len=tmp.size();
	len--;
	for(int i=0;i<=len;i++){
  		int vl=tmp[i].first,p=tmp[i].second;
  		tmp.push_back({vl,p});
		if(vl==0)continue;
		t=p,v=vl+1;
		if(p<pos0){
			while(!vis[t+1]){
				t++;
				while(pos.count(v))v++;
				ans[t]=v;
				pos[v]=t;
			}
		}
		else{
			while(!vis[t-1]){
				t--;
				while(pos.count(v))v++;
				ans[t]=v;
				pos[v]=t;
			}
		}
	}
	t=-1;
	while(!vis[t+1])t++;
	v=ans[t+1]+1;
	for(int i=t;i>=0;i--){
		while(pos.count(v))v++;
		ans[i]=v;
		pos[v]=i;
	}
	t=n;
	while(!vis[t-1])t--;
	v=ans[t-1]+1;
	for(int i=t;i<n;i++){
		while(pos.count(v))v++;
		ans[i]=v;
		pos[v]=i;
	}
    return ans;
}
//10:09 10pts
//11:15 100pts?(-_-)
//不会用交互库
//手写一个
//臣本布衣，躬耕于南阳，苟全性命于乱世，不求闻达于诸侯