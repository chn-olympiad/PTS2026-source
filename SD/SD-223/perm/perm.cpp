//翻盘
#include<bits/stdc++.h>
#include "perm.h"
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define rop(i,a,b) for(int i=a;i<b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define por(i,a,b) for(int i=a;i>b;i--)
#define endl '\n'
#define pii pair<int,int>
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int c,t,pos,cnt,a[30005];
bool vis[30005];
struct node{
	int pos,val;
	bool operator<(node x)const{
		return val<x.val;
	}
};
vector<node>v1,v2,v;
vector<int>ans;
void init(int c,int t){
	return;
}
vector<int>perm(int n){
	v1.clear();
	v2.clear();
	v.clear();
	ans.clear();
	ans.resize(n,0);
	memset(a,0,sizeof(a));
	memset(vis,0,sizeof(vis));
	int res=0,now=n-1,lst=n,mx=0,mn=n;
	while(1){
		now--;
		res=query(0,now);
		if(!res){
			pos=now+1;
			break;
		}
		if(res!=lst)
			v1.push_back({now+1,res});
		lst=res;
	}
	now=0;
	lst=n;
	while(1){
		now++;
		if(now-1==pos)
			break;
		res=query(now,n-1);
		if(res!=lst)
			v2.push_back({now-1,res});
		lst=res;
	}
	vis[0]=1;
	v.push_back({pos,0});
	for(auto i:v1){
		ans[i.pos]=i.val;
		v.push_back(i);
		vis[i.val]=1;
	}
	for(auto i:v2){
		ans[i.pos]=i.val;
		v.push_back(i);
		vis[i.val]=1;
	}
	sort(v.begin(),v.end());
	lst=0;
	for(auto i:v){
		if(!i.val){
			mx=mn=i.pos;
			continue;
		}
		if(i.pos>mx){
			rop(j,mx+1,i.pos)
				a[++cnt]=j;
			mx=i.pos;
		}
		else if(i.pos<mn){
			por(j,mn-1,i.pos)
				a[++cnt]=j;
			mn=i.pos;
		}
	}
	now=0;
	rep(i,1,cnt){
		while(vis[now])
			now++;
		ans[a[i]]=now;
		vis[now]=1;
	}
	return ans;
}
/*
????交互???? 
10:07 100
交互格式别错
求你了 
????延时15分钟????还有死缓???? 
*/

