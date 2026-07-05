#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

void init(int c,int t){

}

const int MAXN=1e5+5;
int a[MAXN];
int suf[MAXN];
int pre[MAXN];
int my_query(int l,int r){
	return query(l-1,r-1);
}
bool vis[MAXN];
set<int> s1;
set<pair<int,int>> s2,s3;
vector<int> perm(int n){
	memset(a,-1,sizeof(a));
	memset(suf,-1,sizeof(suf));
	memset(pre,-1,sizeof(pre));
	int pos=1;
	pre[n]=n;
	for(int i=n-1;i>=1;i--){
		pre[i]=my_query(1,i);
		if(pre[i]==0){
			pos=i+1;
			break;
		}
	}

	suf[1]=n;
	for(int i=2;i<=pos;i++)
		suf[i]=my_query(i,n);

	a[pos]=0;
	for(int i=pos;i<n;i++){
		if(pre[i]!=pre[i+1]) a[i+1]=pre[i];
	}
	for(int i=pos;i>1;i--){
		if(suf[i]!=suf[i-1]) a[i-1]=suf[i];
	}
	
	
	s1.clear();
	memset(vis,0,sizeof(vis));
	for(int i=1;i<=n;i++){
		if(a[i]==-1) s1.insert(i);
		else vis[a[i]]=1;
	}

	s2.clear();
	s3.clear();
	for(int i=pos;i>=1;i--){
		if(i==pos||suf[i]!=suf[i+1]) s2.insert(make_pair(suf[i],i));
	}
	for(int i=pos;i<=n;i++){
		if(i==pos||pre[i]!=pre[i-1]) s3.insert(make_pair(pre[i],i));
	}

	for(int i=0;i<n;i++){
		if(vis[i]) continue;
		pair<int,int> x,y;
		x=*s2.upper_bound(make_pair(i,0));
		y=*s3.upper_bound(make_pair(i,0));

		int L,R,pos;
		L=x.second;
		R=y.second;
		pos=*s1.lower_bound(L);
		if(L<=pos&&pos<=R){
			a[pos]=i;
			s1.erase(pos);
		}
		else{
			cout<<"WA!";
		}
	}

	vector<int> ans;
	for(int i=1;i<=n;i++) ans.push_back(a[i]);
	return ans;
}