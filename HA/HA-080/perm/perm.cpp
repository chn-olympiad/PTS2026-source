#include <bits/stdc++.h>
#include "perm.h"

#define maxn 300
int op;
void init(int c, int t) {
	op=c;
    return;
}

std::vector<int>e;
int qans[maxn][maxn];
int rec[maxn*300];
bool flag,vis[maxn*300];
bool nx[maxn];
int nu[maxn];
int pos;
int ql[maxn*300],qr[maxn*300];

bool check(int n){
	int u[maxn];
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			int l=0;
			for(int k=i;k<=j;k++){
				u[k]=rec[k];
			}
			std::sort(u+i,u+j+1);
			if(u[i]==0){
				for(int k=i+1;k<=j+1;k++){
					if(u[k]!=u[k-1]+1){
						l=u[k-1]+1;
						break;
					}
				}
				if(j-i==0){
					l=1;
				}
			}
			if(l!=qans[i][j]){
				return false;
			}
		}
	}
	return true;
}

void solv(int x,int n){
	if(flag){
		return;
	}
	if(x==n){
		if(check(n)){
			for(int i=0;i<n;i++){
				e.emplace_back(rec[i]); 
			}
			flag=true;
			return;
		}
		return;
	}
	for(int i=0;i<n;i++){
		if(flag){
			return;
		}
		if(vis[i]){
			rec[x]=i;
			vis[i]=false;
			solv(x+1,n);
			vis[i]=true;
		}
	}
}

void dfs(int n){
	int cnt=1;
	for(int i=1;i<n;i++){
		int u=query(0,i);
		nu[i]=u;
		nx[u]=true;
	}
	for(int i=2;i<n;i++){
		if(nu[i]!=nu[i-1]){
			rec[i]=nu[i-1];
		}
	}
	for(int x=1,i=1;x<n;){
		while(rec[x]!=-1){
			x++;
		}
		while(nx[i]){
			i++;
		}
		rec[x]=i;
		nx[i]=true;
	}
	for(int i=0;i<n;i++){
		e.emplace_back(rec[i]);
	}
}

void bfs(int l,int r){
	if(l==r){
		pos=l;
		return;
	}
	int mid=(l+r)/2;
	int u=query(l,mid);
	if(u!=0){
		bfs(l,mid);
	}
	else{
		bfs(mid+1,r);
	}
}

void find(int n){
	rec[pos]=0;
	int v=-1;
	for(int i=0;i<=pos;i++){
		for(int j=pos;j<n;j++){
			int u=query(i,j);
			if(v==-1){
				v=u;
				continue;
			}
			if(u!=v&&v!=n&&rec[j]==-1){
				rec[j]=v;
				nx[v]=true;
			}
			v=u;
		}
	}
	
	v=-1;
	for(int i=n-1;i>=pos;i--){
		for(int j=pos;j>=0;j--){
			int u=query(j,i);
			if(v==-1){
				v=u;
				continue;
			}
			if(u!=v&&v!=n&&rec[j]==-1){
				rec[j]=v;
				nx[v]=true;
			}
			v=u;
		}
	}
	for(int x=0,i=1;x<n;){
		while(rec[x]!=-1){
			x++;
		}
		while(nx[i]){
			i++;
		}
		rec[x]=i;
		nx[i]=true;
	}
	for(int i=0;i<n;i++){
		e.emplace_back(rec[i]);
	}
}

std::vector<int> perm(int n) {
	e.clear();
	flag=false;
	if(op>=9&&op<=10){
		for(int i=1;i<n;i++){
			nx[i]=false;
			rec[i]=-1;
		}
		rec[0]=0;
		dfs(n);
		return e;
	}
	if(op>10){
		for(int i=0;i<n;i++){
			nx[i]=false;
			rec[i]=-1;
		}
		bfs(0,n-1);
		find(n);
		return e;
	}
	qans[0][0]=query(0,0);
	for(int i=0;i<n;i++){
		vis[i]=true;
		for(int j=i;j<n;j++){
			qans[i][j]=query(i, j);
		}
	}
	solv(0,n);
    return e;
}
