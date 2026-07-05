#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
int c,n,m,k,p;
void init(int c, int t) {
	::c=c;
    return;
}
mt19937 rse(time(0));
bool G[19][19];
struct node{
	vector<vector<int>> ops;//p*k
	int calc(){
		static bool tmp[19][19];
		memcpy(tmp,G,sizeof(G));
		for(auto &sth:ops){
			for(int i=0;i<k;i++){
				for(int j=i+1;j<k;j++){
					tmp[sth[i]][sth[j]]^=1;
					tmp[sth[j]][sth[i]]^=1;
				}
			}
		}
		int E=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				E+=tmp[i][j];
			}
		}
		return E;
	}
};
node make_node(int n,int k,int p){
	node tmp;
	vector<int> tmpp(n);
	for(int i=0;i<n;i++){
		tmpp[i]=i+1;
	}
	for(int i=1;i<=p;i++){
		shuffle(tmpp.begin(),tmpp.end(),rse);
		tmp.ops.push_back(vector<int>(tmpp.begin(),tmpp.begin()+k));
	}
	tmp.calc();
	return tmp;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    ::n=n,::m=m,::k=k,::p=p;
    memset(G,0,sizeof(G));
    for(int i=0;i<m;i++){
    	G[u[i]][v[i]]=G[v[i]][u[i]]=true;
	}
	node ans,tmp;
	int E=ans.calc();
	for(int i=1;i<=10000;i++){
		tmp=make_node(n,k,p);
		int tE=tmp.calc();
		if(tE>E){
			E=tE;
			swap(ans,tmp);
		}
		tmp=make_node(n,k,p-1);
		tE=tmp.calc();
		if(tE>E){
			E=tE;
			swap(ans,tmp);
		}
	}
	report(E);
	for(auto &sth:ans.ops){
		invert(sth);
	}
}
