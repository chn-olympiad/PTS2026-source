#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int maxn=3e4+10;
int id;
void init(int c,int T){
	id=c;
	return;
}

int a[1005][1005];
int b[maxn],vis[1005],qwq[1005];
vector<int> p;
int check(int l,int r){
	for(int i=0;i<=9;i++) vis[i]=0;
	for(int i=l;i<=r;i++){
		vis[b[i]]=1;
	}
	for(int i=0;i<=9;i++){
		if(!vis[i]) return i;
	}
	return 10;
}
int fl=0;
void dfs(int x,int n){
	if(fl) return;
	if(x==n){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				if(check(i,j)!=a[i][j]) return;
			}
		}
		for(int i=0;i<n;i++) p.push_back(b[i]);
		fl=1;
		return;
	}
	for(int i=0;i<n;i++){
		if(qwq[i]) continue;
		qwq[i]=1;
		b[x]=i,dfs(x+1,n);
		qwq[i]=0;
	}
}
int pos[maxn],v[maxn],no[maxn];
int k[maxn];

void clean(int n){
	for(int i=0;i<n;i++) pos[i]=v[i]=no[i]=k[i]=0;
	p.clear();
	for(int i=0;i<=1000;i++) vis[i]=qwq[i]=0;
}
std::vector<int> perm(int n) {
	clean(n);
	if(n<=10){
		for(int i=0;i<n;i++){
			for(int j=i;j<n;j++){
				a[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++) b[i]=i;
		fl=0;
		dfs(0,n);
		return p; 
	}

	if(id==9 || id==10){
		p.push_back(0);
		for(int i=0;i<n;i++){
			k[i]=query(0,i);
			if(i==0) continue; 
			if(k[i]!=k[i-1]){
				pos[i]=k[i-1];
				v[k[i-1]]=1;
			}
		} 
		int cnt=0,now=0;
		for(int i=1;i<n;i++){
			if(!v[i]){
				no[++cnt]=i;
			}
		}
		for(int i=1;i<n;i++){
			if(pos[i]) p.push_back(pos[i]);
			else p.push_back(no[++now]);
		}
		return p;
	}
	if(id==11 || id==12){
		int pd=0;
		for(int i=0;i<n;i++){
			int x=query(0,i);
			if(x==0) continue;
			v[x]=1;
			if(pd==0){
				pos[0]=i,pd=1;
				pos[i+1]=x;
				continue;
			}
			pos[i+1]=x;
		}
		int cnt=0;
		for(int i=0;i<n;i++){
			if(!v[i]){
				no[++cnt]=i;
			}
		}
		for(int i=0;i<pos[0];i++){
			p.push_back(no[cnt--]);
		}
		p.push_back(0);
		for(int i=pos[0]+1;i<n;i++){
			p.push_back(pos[i]);
		}
		return p;
	}
	
	for(int i=0;i<n;i++) b[i]=-1;
	b[0]=query(1,n-1);
	b[n-1]=query(0,n-2);
	v[b[0]]=v[b[n-1]]=1;
	for(int i=0;i<n-1;i++){
		k[i]=query(0,i);
		if(k[i]!=k[i-1]){
			b[i]=k[i-1];
			v[k[i-1]]=1;
		}
	}
	for(int i=n-1;i>=0;i--){
		k[i]=query(i,n-1);
		if(k[i]!=k[i+1]){
			b[i]=k[i+1];
			v[k[i+1]]=1;
		}
	}
	int cnt=0,now=0;
	for(int i=1;i<n;i++){
		if(!v[i]){
			no[++cnt]=i;
		}
	}
	for(int i=0;i<n;i++){
		if(b[i]!=-1) p.push_back(b[i]);
		else p.push_back(no[++now]);
	}
	return p;
}
