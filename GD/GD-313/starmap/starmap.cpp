#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void report(int c);
void invert(vector<int> s);
void init(int c,int t);
map<pair<int,int>,int> mapp;
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v){
	srand(time(0));
	mt19937 rnd(rand());
	int cnt=0;
	for(int i=0;i<m;i++){
		mapp[{min(u[i],v[i]),max(u[i],v[i])}]=1;
		cnt++;
	}
	int kkk=0;
	for(int i=1;i<=5*p;i++){
		vector<int> vec;
		for(int j=1;j<=n;j++){
			if((int)vec.size()==k) break;
			int x=rnd()%(n-j+1);
			if(x<k-(int)vec.size()){
				vec.push_back(i);
			}
		}
		int tmp=0;
		for(auto j:vec){
			for(auto jj:vec){
				if(jj>=m) continue;
				if(mapp[{jj,j}]==1) tmp--;
				else tmp++;
			}
		}
		if(tmp>=0){
			invert(vec);
			for(auto j:vec){
				for(auto jj:vec){
					if(jj>=m) continue;
					if(mapp[{jj,j}]==1) mapp[{jj,j}]=0;
					else mapp[{jj,j}]++;
				}
			}
			cnt+=tmp;
			kkk++;
		}
		if(kkk==p) break;
	}
	report(cnt);
}
