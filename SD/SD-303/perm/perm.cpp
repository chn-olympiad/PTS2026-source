#include "perm.h"
#include <stdio.h>
#include <bits/stdc++.h>
void init(int c,int t){
    return;
}
std::vector <int> perm(int n){
	std::vector <bool> vis(n,false);
    std::vector <int> ans(n,-1);
    ans[0]=query(1,n-1);
    vis[ans[0]]=true;
    ans[n-1]=query(0,n-2);
    vis[ans[n-1]]=true;
    std::vector <int> q(n,-1);
    q[0]=ans[0],q[n-1]=ans[n-1];
    for(int l=2;l<n;l++){
    	q[l-1]=query(l,n-1);
    	vis[q[l-1]]=true;
    	if(q[l-1]!=q[l-2]) ans[l-1]=q[l-1];
	}
	bool flag=true;
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			flag=false;
			break;
		}
	}
	if(flag){
		return ans;
	}
	flag=true;
	for(int r=n-2;r>=0&&flag;r--){
		int tq=query(0,r);
		for(int i=std::min(tq,q[r+1]);i<=std::max(tq,q[r+1]);i++){
			if(!vis[i]){
				vis[i]=true;
				ans[i]=i;
				break;
			}
		}
	}
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			for(int j=0;j<n;j++){
				if(!vis[j]){
					vis[j]=true;
					ans[i]=j;
					break;
				}
			}
		}
	}
	return ans;
}
