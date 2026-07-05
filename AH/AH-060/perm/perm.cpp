#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C,T;
void init(int c,int t){
	C=c,T=t;
}
vector<int> perm(int n){
	vector<int> a(n,-1);
	int p0=-1;
	for(int i=0;i<n;i++)
		if(query(i,i)) p0=i;
	a[p0]=0;
	int l=p0,r=p0,fi=1;
	vector<int> b;
	for(int i=1;i<n;i++){
		if(fi>i){
			for(int j=l;j<=r;j++) if(a[j]==-1){a[j]=i;break;}
			continue;
		}
		bool pd=0;
		for(int j=l-1;j>=0;j--){
			int q=query(j,r);
			if(q>fi){
				pd=1;
				a[j]=fi;
				l=j;
				fi=q;
				break;
			}
		}
		if(pd) continue;
		for(int j=r+1;j<n;j++){
			int q=query(l,j);
			if(q>fi){
				pd=1;
				a[j]=fi;
				r=j;
				fi=q;
				break;
			}
		}
	}
	//for(int v:a) cerr<<v<<' ';
	return a;
}
//cd AH-060/perm;g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static;./perm
