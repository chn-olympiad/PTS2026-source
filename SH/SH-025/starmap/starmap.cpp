#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=509;
void init(int c,int t){
	return;
}
bool d[N][N];
int ql[N],cnt,ds[N];
vector <vector<int> > op;
void work(vector <int> vec){
	for(int i=0;i<vec.size();i++)
		for(int j=0;j<vec.size();j++) d[vec[i]][vec[j]]^=1;
	op.push_back(vec);
}
vector <int> tmp;
void starmap(int n,int m,int k,int p,vector <int> u,vector <int> v){
	if(k==3){
		for(int i=1;i<=n;i++)
			for(int j=1;j<=n;j++) d[i][j]=0;
		for(int i=0;i<m;i++) d[u[i]][v[i]]=d[v[i]][u[i]]=1;
		for(int i=1;i<=n;i++){
			cnt=0;
			for(int j=1;j<=n;j++)
				if(i!=j&&!d[i][j]) ql[++cnt]=j;
			for(int j=1;j+1<=cnt;j+=2){
				tmp.clear();
				tmp.emplace_back(i);
				tmp.emplace_back(ql[j]);
				tmp.emplace_back(ql[j+1]);
				work(tmp);
			}
		}
		int ans=0;
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(d[i][j]) ans++;
		report(ans);
		for(auto p:op) invert(p);
		vector <vector<int> >().swap(op);
		return;
	}
	for(int i=1;i<=n;i++) ds[i]=0;
	for(int i=0;i<m;i++) ds[u[i]]++,ds[v[i]]++;
	int ans=n*(n-1);
	if(k&1){
		for(int i=1;i<=n;i++)
			if((n-1-ds[i])&1) ans--;
	}
	if((ans/2-m)%2==1&&(k*(k-1)/2)%2==0) ans-=2;
	if(k%2==1&&ans==n*(n-1)-2) ans-=4;
	report(ans/2);
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static