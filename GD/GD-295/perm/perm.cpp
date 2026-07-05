#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
vector<int> p;
void init(int c, int t) {
    return;
}
queue<int> rest;
int ans[30005];
int idx,t;
int _query(int l,int r){
	return min((l==idx?t:ans[l]),ans[r]);
}
vector<int> perm(int n) {
//	freopen("aaa.out","w",stdout);
	p.resize(n,-1);
	int L=0,R=n-2;
	ans[n-1]=n;
	while(1){
		ans[R]=query(0,R);
		if(ans[R]==0) break;
		R--;
	}
	idx=L=++R;
	ans[0]=n;
	for(int i=1;i<R;i++) ans[i]=query(i,n-1);
	t=query(idx,n-1);
	p[R]=0;
	int lst=0;
	for(int i=1;i<n;i++){
//		cout<<i<<'\n';
//		system("pause");
		if(lst>i){
			p[rest.front()]=i;
			rest.pop();
			continue;
		} 
		if(ans[R]>i){
			L--;
			while(1){
				int k=_query(L,R);
//				cout<<L<<' '<<R<<'\n';
//				system("pause");
				if(k>i){
					lst=k;
					p[L]=i;
					break;
				}
				rest.push(L--);
			}
		}
		else{
			R++;
			while(1){
				int k=_query(L,R);
//				cout<<L<<' '<<R<<'\n';
//				system("pause");
				if(k>i){
					lst=k;
					p[R]=i;
					break;
				}
				rest.push(R++);
			}
		}
	}
//	cout<<"aaa"<<'\n';
//	system("pause");
	return p;
}
