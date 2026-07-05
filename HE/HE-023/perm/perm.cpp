#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

int c,t;
int n;
vector<int> v;

void init(int c,int t){
	return;
}


vector<int> p(int n){
	
	vector<int> x;
	for(int i=0;i<n;i++) x.push_back(i);
	
	return x;
}

int main(){
	
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	
	cin>>c>>t;
	init(c,t);
	
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			int x;
			cin>>x;
			v.push_back(x);
		}
	}
	
	return 0;
}
