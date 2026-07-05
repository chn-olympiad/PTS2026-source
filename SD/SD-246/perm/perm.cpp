#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
bool vis[30005],flag;
int a[300005];
void init(int c,int t){
	if(c==9||c==10)flag=1;
	return;
}
vector<int>perm(int n){
	memset(vis,0,sizeof(vis));
	memset(a,0,sizeof(a));
	vector<int>q;
	if(flag){
		int ans=query(0,n-1);
		a[1]=0;
		vis[0]=1;
		for(int i=n-1;i>=1;i--){
			int ans2=query(0,i-1);
			if(ans>ans2){
				a[i+1]=ans2;
				ans=ans2;
				vis[ans]=1;
			}
		}
		queue<int>qq;
		for(int i=0;i<n;i++)if(!vis[i])qq.push(i);
		for(int i=2;i<=n;i++){
			if(!a[i]){
				a[i]=qq.front();
				qq.pop();
			}
		}
		for(int i=1;i<=n;i++)q.push_back(a[i]);
		return q;
	}
	int ans=query(1,n);
	for(int i=n-1;i>=1;i--){
		int ans2=query(1,i);
		if(ans>ans2){
			q.push_back(ans2);
			ans=ans2;
			vis[ans]=1;
		}
		else break;
	}
	for(int i=0;i<n;i++)if(!vis[i])q.push_back(i);
	reverse(q.begin(),q.end());
	return q;
}
