#include<bits/stdc++.h>
using namespace std;
#include "perm.h"
vector <int> ans;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    ans.clear();
    int a[n+20];
    bool vis[n];
    int pos=1;
    memset(a,-1,sizeof(a));
    memset(vis,false,sizeof(vis));
    for(int r=n-1;r>=1;r--){
		int x=query(0,r-1);
		if(x==0){
			pos=r+1;
			break;
		}
	}
	int now=0;
	if(pos==1){
		a[pos]=0;
		now=query(0,n-2);
		a[n]=now;
		vis[now]=1;
		for(int i=n-2;i>=1;i--){
			int res=query(pos-1,i-1);
			if(res<now){
				a[i+1]=res;
				now=res;
				vis[now]=1;
			}
		}
		int cnt=1;
		while(vis[cnt])cnt++;
		for(int i=1;i<=n;i++){
			if(a[i]!=-1&&a[i]!=0)ans.push_back(a[i]);
			else if(i==pos)ans.push_back(0);
			else{
				ans.push_back(cnt);
				vis[cnt]=1;
				while(vis[cnt])cnt++;
			}
		}
		return ans;
	}
	else{
		a[pos]=0;
		now=query(0,n-2);
		a[n]=now;
		vis[now]=1;
		for(int i=0;i<pos;i++){
			now=query(i,n-1);
			for(int j=n-1;j>=pos;j--){
				int res=query(i,j);
				if(res<now){
					a[i+1]=res;
					now=res;
					vis[now]=1;
				}
			}
		}
		now=query(1,n-1);
		a[1]=now;
		vis[now]=1;
		for(int i=n-1;i>pos;i--){
			now=query(1,i);
			for(int j=0;j<=pos;j++){
				int res=query(j,i);
				if(res<now){
					a[j+1]=res;
					now=res;
					vis[now]=1;
				}
			}
		}
		int cnt=1;
		while(vis[cnt])cnt++;
		for(int i=1;i<=n;i++){
			if(a[i]!=-1&&a[i]!=0)ans.push_back(a[i]);
			else if(i==pos)ans.push_back(0);
			else{
				ans.push_back(cnt);
				vis[cnt]=1;
				while(vis[cnt])cnt++;
			}
		}
		return ans;
	}
}
