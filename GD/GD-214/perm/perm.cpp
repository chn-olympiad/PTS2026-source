#include<bits/stdc++.h>
#include"perm.h"
const int N=3e4+5;
using namespace std;
int fl;
void init(int c,int t){
	if(c==9||c==10)fl=1;
}
int ned[N],pl[N],cnt;
vector<pair<int,int>>th[N];
int x,y,las;
map<pair<int,int>,int>mp,vis;
int _query(int a,int b){
	if(vis[{a,b}])return mp[{a,b}];
	vis[{a,b}]=1;return mp[{a,b}]=query(a,b);
}
void move1(){
	while(1){
		y++;
		int d=_query(x,y);
		if(d==las+1)continue;
		th[y].push_back({las+1,y});
		for(int j=las+2;j<d;j++)th[x].push_back({j,y});
		las=d-1;
		return;
	}
}
void move2(){
	while(1){
		x--;
		int d=_query(x,y);
		if(d==las+1)continue;
		th[x].push_back({las+1,x});
		for(int j=las+2;j<d;j++)th[x].push_back({j,y});
		las=d-1;
		return;
	}
}
vector<int>perm(int n){
	vector<int>ans(n,0);
	memset(ned,0,sizeof(ned)),memset(pl,0,sizeof(pl)),cnt=0;
	for(int i=0;i<n;i++)th[i].clear();
	mp.clear(),vis.clear();
	if(fl){
		ans[0]=0;
		int las=0;
		for(int i=1;i<n;i++){
			int x=_query(0,i);
			if(x!=las+1){
				ans[i]=las+1;
				for(int j=las+2;j<x;j++)ned[j]=1;
			}
			las=x-1;
		}
		for(int i=1;i<n;i++)if(!ans[i])pl[++cnt]=i;
		for(int i=1,j=1;i<n;i++)if(ned[i])ans[pl[j]]=i,j++;
		return ans;
	}
	int l=0,r=n-1;
	while(l<r){
		int mid=(l+r)>>1;
		if(_query(0,mid)!=0)r=mid;
		else l=mid+1;
	}
	th[r].push_back({0,r});
	x=y=r,las=0;
	while(x!=0||y!=n-1){
		if(x==0)move1();
		else if(y==n-1)move2();
		else{
			if(_query(0,y)==las+1)move1();
			else move2();
		}
	}
	priority_queue<pair<int,int>>qq;
	for(int i=0;i<n;i++){
		for(pair<int,int>_:th[i]){
			int x=_.first,d=_.second;
			qq.push({-d,x});
		}
		int xx=qq.top().second;
		ans[i]=xx,qq.pop();
	}
	return ans;
}
