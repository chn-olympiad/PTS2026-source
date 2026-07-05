#include "starmap.h"
#include<bits/stdc++.h>
#define pir std::pair<int,int>
#define mkp std::make_pair
const int maxn=505,maxm=250005;

void init(int c,int t){
	return;
}

std::map<pir,int>mp;
void Insert(int u,int v){
	mp[mkp(u,v)]=mp[mkp(v,u)]=1;
}

int N,a[maxn];
int Chk(int x){
	int tt=0,s=0;
	for(int i=1;i<=N;i++){
		if((1<<(i-1))&x) a[++tt]=i;
	}
	for(int i=1;i<=tt;i++){
		for(int j=i+1;j<=tt;j++){
			if(mp[mkp(a[i],a[j])]) s--;
			else s++;
		}
	}
	return s;
}

void Op(int x){
	int tt=0;
	for(int i=1;i<=N;i++){
		if((1<<(i-1))&x) a[++tt]=i;
	}
	for(int i=1;i<=tt;i++){
		for(int j=i+1;j<=tt;j++){
			if(mp[mkp(a[i],a[j])]) mp[mkp(a[i],a[j])]=mp[mkp(a[j],a[i])]=0;
			else mp[mkp(a[i],a[j])]=mp[mkp(a[j],a[i])]=1;
		}
	}
}

int Get_cnt(int x){
	int s=0;
	for(int i=1;i<=N;i++){
		if((1<<(i-1))&x) s++;
	}
	return s;
}

int use[10005];
std::vector<int>vt[maxn];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	N=n;
	mp.clear();
    for(int i=1;i<=m;i++){
    	Insert(u[i-1],v[i-1]);
	}
	int ans=m; int S=(1<<n)-1,tot=0;
	for(int i=0;i<=S;i++){
		if(Get_cnt(i)==k) use[++tot]=i;
	}
	int ma=0;
	for(int i=1;i<=p;i++){
		ma=0; int ok=0;
		for(int j=1;j<=tot;j++){
			int tmp=Chk(use[j]);
			if(ma<tmp) ma=tmp,ok=use[j];
		}
		if(ma){
			ans+=ma;
			Op(ok);
			for(int j=1;j<=n;j++)
				if((1<<(j-1))&ok) vt[i].push_back(j);
		}
	}
	report(ans);
	for(int i=1;i<=p;i++){
		if(vt[i].empty()) continue;
		invert(vt[i]);
		vt[i].clear();
	}
}
