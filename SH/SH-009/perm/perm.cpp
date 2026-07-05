#include<bits/stdc++.h>
#include"perm.h"

using namespace std;

const int N=3e4+9;

int fa[N];
inline void Init(int n){for(int i=0;i<=n;i++) fa[i]=i;}
inline int Find(int x){return fa[x]==x?x:fa[x]=Find(fa[x]);}
inline void Merge(int x,int y){fa[Find(y)]=Find(x);}

void init(int c,int t){return ;}
vector<int> perm(int n){
	int t=0;
	vector<int> pre(n,0),suf(n,0),p(n,0);
	
	pre[n-1]=suf[0]=n;
	for(int i=n-2;~i;i--){
		pre[i]=query(0,i);
		if(!pre[i]){
			t=i+1;
			break ;
		}
	}
	for(int i=1;i<=t;i++) suf[i]=query(i,n-1);

	vector<int> vis(n,0),siv(n,0);
	p[t]=0,vis[t]=1,siv[0]=1;
	for(int i=t-1;~i;i--){
		if(suf[i]!=suf[i+1]){
			p[i]=suf[i+1];
			siv[p[i]]=1;
			vis[i]=1;
		}
	}
	for(int i=t+1;i<n;i++){
		if(pre[i]!=pre[i-1]){
			p[i]=pre[i-1];
			siv[p[i]]=1;
			vis[i]=1;
		}
	}
	
	Init(n);
	for(int i=0;i<n;i++) if(vis[i]) Merge(i+1,i);
	vector<int> L(n,0),R(n,n-1);
	for(int i=t;i<n;i++) R[pre[i]-1]=min(R[pre[i]-1],i);
	for(int i=t;~i;i--) L[suf[i]-1]=max(L[suf[i]-1],i);
	for(int i=n-2;~i;i--){
		L[i]=max(L[i],L[i+1]);
		R[i]=min(R[i],R[i+1]);
	}
	for(int i=0;i<n;i++){
		if(siv[i]) continue ;
		int pos=Find(L[i]);
		Merge(pos+1,pos);
		p[pos]=i;
	}
	
	return p;
}