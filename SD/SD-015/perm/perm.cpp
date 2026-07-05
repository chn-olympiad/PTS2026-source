#include "perm.h"
#include<bits/stdc++.h>
#define N 30005
using namespace std;

void init(int c, int t) {
    return;
}

int pre[N],suf[N],ans[N],vis[N];
vector<int> v[N];

vector<int> perm(int n) {
	int pos=0;
	while(pos<n-1){
		pre[pos]=query(pos+1,n-1);
		if(pre[pos]==0) break;
		else pos++;
	}
	for(int i=n-1;i>pos;i--) suf[i]=query(0,i-1);
	for(int i=0;i<pos;i++){
		if(i==0||pre[i]!=pre[i-1]) ans[i]=pre[i],vis[pre[i]]=1;
		else v[pre[i]].push_back(i);
	}
	for(int i=n-1;i>pos;i--){
		if(i==n-1||suf[i]!=suf[i+1]) ans[i]=suf[i],vis[suf[i]]=1;
		else v[suf[i]].push_back(i);
	}
	vis[0]=1;
	vector<int> st;
	for(int i=0;i<n;i++){
		for(int x:v[i]) st.push_back(x);
		v[i].clear();
		if(!vis[i]){
			ans[st.back()]=i;
			st.pop_back();
		}
	}
	vector<int> ans2;
	for(int i=0;i<n;i++) ans2.push_back(ans[i]);
	for(int i=0;i<n;i++) pre[i]=suf[i]=ans[i]=vis[i]=0;
	return ans2;
}

/*

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
perm.exe < in.txt


*/
