#include<bits/stdc++.h>
#include<perm.h>
#define ll long long
#define INF 0x3f3f3f3f
#define LINF 0x3f3f3f3f3f3f3f3f
using namespace std;
const int N=1e6+9;
int n,m,a[N];
bool o=0;
vector<int> res;
inline int ask1(int l,int r){
	bitset<15> vis=0;
	for(int i=l;i<=r;i++){
		vis[a[i]]=1;
	}
	for(int i=0;i<n;i++){
		if(!vis[i]) return i;
	}
	return n;
}

void check(){
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			if(ask1(i,j)!=query(i-1,j-1)){
				return ;
			}
		}
	}
	for(int i=1;i<=n;i++){
		res.push_back(a[i]);
	}
	o=1;
}
bitset<15> ins;
void dfs(int p,int it){
	if(o) return ;
	if(p==n+1){
		check();
		return ;
	}
	for(int i=0;i<n;i++){
		if(ins[i]) continue;
		a[p]=i;
		ins[i]=1;
		dfs(p+1,i);
		ins[i]=0;
	}
}

vector<int> perm(int n_n){
	n=n_n;
	o=0;
	res.clear();
	ins.reset();
	dfs(1,0);
	return res;
}

void init(int c,int t){
	return ;
}

/*
 g++ grader.cpp template_perm.cpp -o perm -std=gnu++14 -O2 -static

0 1
6
4 2 3 5 0 1



*/
