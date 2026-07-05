#include "starmap.h"
#include<cstring>
#include<algorithm>
#include <iostream>
const int N=510;
using namespace std;
bool g[N][N];
int b[N];
int c;
void init(int c, int t) {
    ::c=c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	if(c>=8){
		report(n*(n-1)/2);
		return;
	}
	memset(g,0,sizeof g);
	memset(b,0,sizeof b);
    for(int i=0;i<m;++i)g[u[i]][v[i]]=g[v[i]][u[i]]=1;
    vector<vector<int> > op;
	for(int i=n-k+1;i<=n;++i)b[i]=1;
	do{
		vector<int> q;
		for(int i=1;i<=n;++i)if(b[i])q.push_back(i);
		int cnt=0;
		for(int i=0;i<k;++i)
			for(int j=i+1;j<k;++j){
				if(g[q[i]][q[j]])--cnt;
				else ++cnt;
			}
		// for(int j:q)cout<<j<<" ";
		// 	cerr<<"\n"<<cnt<<"\n";
		if(cnt>0){
		for(int i=0;i<k;++i)
			for(int j=i+1;j<k;++j){
				g[q[i]][q[j]]^=1;
			}
			op.push_back(q);
			m+=cnt;
		}
	}while(next_permutation(b+1,b+1+n));
	// cerr<<m<<"\n";
	report(m);
	for(auto i:op){
		// for(int j:i)cout<<j<<" ";
		// 	cout<<"\n";
		invert(i);
	}
}
