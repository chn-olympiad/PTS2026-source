#include<bits/stdc++.h>
#include "perm.h"
#define maxn 30004
#define pii std::pair<int,int>
#define pb push_back
#define fi first
#define se second
int C,T,mex[maxn],vis[maxn];
void init(int c,int t){
	C=c,T=t;
}
std::vector<int> a;
std::vector<pii> pnt;
void set(int id,int v){
	a[id]=v,vis[v]=1;
} 
std::vector<int> perm(int n){
	a.resize(n);
	int P=n;mex[0]=n; 
	for(int i=1;i<=n-1;i++){
		mex[i]=query(i,n-1);
		if(mex[i]==0){
			P=i-1;break;
		}
	}
	set(P,0);
	for(int i=P-1;i>=0;i--){
		if(mex[i]!=mex[i+1]){
			set(i,mex[i+1]);
			pnt.pb({mex[i+1],i});
		} 
	}
	mex[n-2]=n;
	for(int i=P;i<=n-2;i++){
		mex[i]=query(0,i);
	}
	for(int i=P+1;i<=n-1;i++){
		if(mex[i]!=mex[i-1]){
			set(i,mex[i-1]);
			pnt.pb({mex[i-1],i});
		} 
	}
	std::sort(pnt.begin(),pnt.end());
	std::queue<int> que;
	int L=P,R=P;
	for(pii e:pnt){
		int x=e.se;
		if(x>R){
			for(int i=R+1;i<=x-1;i++) que.push(i);
			R=x;
		}else{
			for(int i=L-1;i>=x+1;i--) que.push(i);
			L=x;
		}
	}
	int p=0;
	while(!que.empty()){
		int x=que.front();que.pop();
		while(vis[p]) p++;
		set(x,p);
	}
	pnt.clear();
	for(int i=0;i<=n-1;i++){
		mex[i]=vis[i]=0;
	}
	return a;
}
/*
11:10 2*n+log n
11:37 n+1+log n
11:43 n+2
11:47 n
*/

