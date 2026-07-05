#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[100001],c1[100001];
vector<int>ans;
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	while(t--){
		memset(c1,0,sizeof(c1));
		int n;
		cin>>n;
		for(int i=1;i<=n;i++) cin>>a[i];
		ans.clear();
		ans.push_back(0);
		for(int i=1;i<n;i++){
			int x=query(0,i);
			for(int j=x+1;j<n;j++){
				if(!c1[j]){
					ans.push_back(x);
					c1[j]=1;
				}
			}
		}
		perm(n);
	}
}
vector<int> perm(int n){
	return vector<int>ans;
}
