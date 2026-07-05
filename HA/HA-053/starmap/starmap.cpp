//g++ grader.cpp starmap.cpp -o starmap -O2 -static -std=gnu++14
#include <bits/stdc++.h>
#include "starmap.h"

#define maxn 555
using namespace std;
vector<int> e[maxn];
bitset<maxn> mp[maxn];
pair<int,int> cnt[maxn];
void init(int c, int t) {
    return;
}
int count(int n){
	int sum=0;
	for(int i=1;i<=n;i++){
		int cont=0;
		for(int j=i+1;j<=n;j++){
			if(mp[i][j]) cont++;
		}
		cnt[i].first = cont;
		cnt[i].second = i;
		sum+=cont;
	}
	return sum;
}

void moniyishi(vector<int> s){
	for(auto i:s){
		for(auto j:s){
			if(i==j) continue;
			mp[i][j] =1^mp[i][j];
		}
	}
}
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
	memset(mp,0,sizeof(mp));
	vector<vector<int> > ys;
    for(int i=0;i<m;i++){
    	mp[u[i]][v[i]] = 1;
    	mp[v[i]][u[i]] = 1;
	}
	count(n);
    int mans=m,times=0;
    for(int i=0;i<p;i++){
    	sort(cnt+1,cnt+n+1);
    	vector<int> s(k);
    	for(int i=1;i<=k;i++){
    		s[i-1]=cnt[i].second;
		}
		ys.push_back(s);
		moniyishi(s);
		int ansnow=count(n);
		if(ansnow>mans){
			mans=ansnow;
			times=i;
		}
	} 
	report(mans);
	for(int i=0;i<=times;i++){
		invert(ys[i]); 
	}
}
/*
I是神人，这是me第二次写交互题。这是省选赛场。连着两道交互，I暴力都不会打。
*/

