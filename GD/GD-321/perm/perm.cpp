#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;
const int N=104;
ll C,nn,b[N],a[N][N];
bool ok,h[N],vis[N];
vector<int> ans;
void init(int c,int t){
	C=c;
	return;
}
void dfs(ll cur){
	if(cur>=nn){
		ok=true;
		for(int i=0;i<nn;i++){
			ans[i]=b[i];
		}
		return;
	}
	for(int i=0;i<nn;i++){
		if(!vis[i]){
			vis[i]=true;
			b[cur]=i;
			ll now=0;
			bool flag=true;
			for(int j=cur;j>=0;j--){
				h[b[j]]=true;
				while(h[now]){
					now++;
				}
				if(a[j][cur]!=now){
					flag=false;
					break;
				}
			}
			for(int j=cur;j>=0;j--){
				h[b[j]]=false;
			}
			if(flag){
				dfs(cur+1);
				if(ok){
					return;
				}
			}
			vis[i]=false;
		}
	}
}
vector<int> perm(int n){
	nn=n;
	ans.resize(n);
	vector<int> pos;
	if(C>=11&&C<=12){
		ll lst=0,id=-1;
		for(int i=0;i<n;i++){
			ll now=query(0,i);
			if(now!=lst){
				ans[i]=lst;
				for(int j=lst+1;j<now;j++){
					ans[id--]=j;
				}
				lst=now;
			}else{
				id=i;
			}
		}
	}else if(C>=13&&C<=14){
		ll r=n-1,lst=0;
		for(int i=0;i<n;i++){
			ll now=query(0,i);
			if(now==lst){
				while(vis[r]){
					r--;
				}
				ans[i]=r;
				vis[r]=true;
			}else{
				ans[i]=lst;
				vis[lst]=true;
			}
		}
	}else{
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				a[i][j]=query(i,j);
			}
		}
		ok=false;
		dfs(0);
	}
	return ans;
}
