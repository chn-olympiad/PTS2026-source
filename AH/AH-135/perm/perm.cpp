#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t){
	return;
}
int qy[15][15],a[15],vis[15],ans[15],f,last[100000];
bool check(int now,int x){
	for(int i=0;i<now;i++){
		vector<int>tmp(50);
		for(int kp=i;kp<now;kp++)tmp[a[kp+1]]=1;
		int val=2e9;
		for(int j=0;j<=20;j++){
			if(!tmp[j]){
				val=j;
				break;
			}
		}
		if(val!=qy[i][now-1])return 0;
	}
	return 1;
}
void dfs(int now,int n){
	if(f)return;
	if(now==n+1){
		f=1;
		for(int i=1;i<=n;i++)ans[i]=a[i];
		return;
	}
	for(int i=0;i<n;i++){
		if(vis[i]!=0)continue;
		a[now]=i;
		if(check(now,i)){
			a[now]=i;
			vis[i]=1;
			dfs(now+1,n);
			vis[i]=0;
		}
	}
}
std::vector<int> perm(int n){
	vector<int>s;
	if(n<=10){
		memset(qy,0,sizeof(qy));
		memset(ans,0,sizeof(ans));
		memset(vis,0,sizeof(vis));
		f=0;
		for(int i=0;i<n;i++)for(int j=i;j<n;j++)qy[i][j]=query(i,j);
		dfs(1,n);
		for(int i=1;i<=n;i++)s.push_back(ans[i]);
	}else if(n>100){
		if(query(0,0)!=0){
			int pos=0;
			for(int i=1;i<n;i++){
				if(query(0,i)!=1){
					pos=i;
					break;
				}
			}
			memset(last,0,sizeof(last));
			memset(ans,0,sizeof(ans));
			int maxx=query(0,pos);
			for(int i=0;i<maxx;i++)last[i]=1;
			int sh=maxx;
			for(int i=pos+1;i<n;i++){
				int tmp=query(0,i);
				if(tmp!=sh){
					ans[i]=sh;
					last[sh]=1;
				}
				sh=tmp;
			}
			ans[0]=0,ans[pos]=1;
			int i;
			for(i=1;i<pos&&i<=maxx-2;i++)ans[i]=i+1;
			int need=maxx+1;
			for(;i<pos;i++){
				while(last[need]&&need<n)need++;
				ans[i]=need;
				last[need]=1;
			}
			for(;i<n;i++){
				if(!ans[i]){
					while(last[need]&&need<n)need++;
					ans[i]=need;
					last[need]=1;
				}
			}
			for(int i=0;i<n;i++)s.push_back(ans[i]);
		}
	}else{
		for(int i=0;i<n;i++)s.push_back(i);
	}
	return s;
}
