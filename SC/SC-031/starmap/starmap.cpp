#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;

const int N=510;

void init(int c, int t);

bitset<N> bit[N],ch;

int ask(int n){
	int res=0;
	for(int i=1;i<=n;i++) res+=bit[i].count();
	return res;
}

vector<vector<int> > num,tans;

vector<int> vec;

void get(int n,int k,int pl){
	if((int)vec.size()==k){
		num.push_back(vec);
		return;
	}
	if(pl>n) return;
	for(int i=pl;i<=n;i++){
		vec.push_back(i);
		get(n,k,i+1);
		vec.pop_back();
	}
}

int count(vector<int> nm){
	ch=0;
	for(auto i:nm) ch[i]=1;
	int res=0;
	for(auto i:nm){
		ch[i]=0;
		res+=(ch&bit[i]).count();
	}
	return res;
}

void change(vector<int> nm){
	ch=0;
	for(auto i:nm) ch[i]=1;
	for(auto i:nm){
		ch[i]=0;
		bit[i]^=ch;
	}
}

void starmap(int n, int m, int k, int p,vector<int> u,vector<int> v){
	for(int i=0;i<m;i++){
		if(u[i]>v[i]) swap(u[i],v[i]);
		bit[u[i]][v[i]]=1;
	}
    get(n,k,1);
    int sum=k*(k-1)/2,ans=m;
    while(p--){
    	bool flag=false;
    	for(auto i:num){
    		int tot=count(i);
    		if(tot<sum-tot){
    			ans-=tot,ans+=sum-tot;
    			change(i);
    			tans.push_back(i);
    			flag=true;
    			break;
			}
		}
		if(!flag) break;
	}
	report(ans);
	for(auto i:tans) invert(i);
}