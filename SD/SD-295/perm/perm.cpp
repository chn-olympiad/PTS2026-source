#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN=3e4+10;
int p[MAXN];
void init(int c,int t){
	return ;
}
vector<int> perm(int n){
	int m=1,pos=0;
	while(m){
		p[pos]=query(pos,n-1);
		m=p[pos++];
	}
	m=1,pos=n-1;
	while(m){
		p[pos]=query(1,pos-1);
		m=p[pos--];
	}
	vector<int> res;
	for(int i=0;i<n;i++){
		res.push_back(p[i]);
	}
	return res;
}
