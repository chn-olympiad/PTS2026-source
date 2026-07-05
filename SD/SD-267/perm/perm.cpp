#include "perm.h"
#include<bits/stdc++.h>
#define up(_i,_l,_r) for(auto _i=_l;_i<=_r;_i++)
#define ll long long
#define endl '\n'
using namespace std;

void init(int c, int t) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
    return;
}
int a[5005][5005];
int my_ask(vector<int> p,int n,int l,int r){
	bool ok[30005];
	up(i,l-1,r-1) ok[p[i]]=1;
	up(i,0,n-1){
		if(!ok[i]) return i;
	}
}
/*
0 1
6
4 2 3 5 0 1
*/
vector<int> perm(int n) {
	up(l,1,n){
		up(r,l,n){
			a[l][r]=query(l,r);
		}
	}
	vector<int> p;
	up(i,1,n) p.push_back(i);
	do{
		bool ok=1;
		up(l,1,n){
			up(r,1,n){
				if(my_ask(p,n,l,r)!=a[l][r]){
					ok=0;break;
				}
			}
		}
		if(ok) return p;
	}while(next_permutation(p.begin(),p.end()));
	return p;
}
