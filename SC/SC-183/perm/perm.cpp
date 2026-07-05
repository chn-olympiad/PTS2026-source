#include<bits/stdc++.h>
#include"perm.h"
using namespace std;

const int N=3e4+5;
int n,p[N];
int pre[N],suf[N];
void init(int c,int t){
	return;
}
vector<int> perm(int nn){
	n=nn;
	for(int i=0;i<=n+1;i++) p[i]=pre[i]=suf[i]=0;
	int xd=n;
	for(int i=1;i<n;i++){
		pre[i]=query(i,n-1);
		if(pre[i]==0){
			xd=i;
			break;
		}
	}
	for(int i=n;i>xd;i--){
		suf[i]=query(0,i-2);
	}
	pre[0]=suf[n+1]=n+1;
	for(int i=1;i<=n;i++){
		if(pre[i]!=pre[i-1]){
			p[i]=pre[i];
		}
		if(suf[i]!=suf[i+1]){
			p[i]=suf[i];
		}
	}
	set<int> st;
	for(int i=0;i<n;i++) st.insert(i);
	for(int i=1;i<=n;i++){
		if(p[i]) st.erase(p[i]);
	}
	for(int i=1;i<=n;i++){
		if(!p[i]){
			int dudu=max(pre[i],suf[i]);
			int x=*st.lower_bound(dudu);
			p[i]=x;
			st.erase(x);
		}
	}
	vector<int> res;res.clear();
	for(int i=1;i<=n;i++) res.push_back(p[i]);
	return res;
}