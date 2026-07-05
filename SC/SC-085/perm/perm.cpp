#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
void init(int c,int t){
	
}
int vis[N],mn[N];
struct Q{
	int i,mn;
	friend bool operator<(Q t1,Q t2){
		return t1.mn>t2.mn;
	}
};
std::vector<int> perm(int n){
	vector<int>ans;
	memset(vis,0,sizeof(vis));
	memset(mn,-1,sizeof(mn));
	ans.resize(n,-1);
	ans[0]=query(1,n-1);ans[n-1]=query(0,n-2);
	int l=1,r=n-2,sd=min(ans[0],ans[n-1]);
	if(ans[0]==0)l=0,sd=ans[n-1];
	if(ans[n-1]==0)r=n-1,sd=ans[0];
	int le=l,ri=r;
	while(l<r){
		int p=0x3f3f3f3f;
		if(ans[l]!=0)p=query(l+1,ri);
		if(p<sd)ans[l]=p,le=l;
		else mn[l]=sd;
		int q=0x3f3f3f3f;
		if(ans[r]!=0)q=query(le,r-1);
		if(q<sd)ans[r]=q,ri=r;
		else mn[r]=sd;
		sd=min(p,q);
		if(ans[l]!=0)l++;
		if(ans[r]!=0)r--;
	}
	for(int i=0;i<=n-1;i++)if(ans[i]!=-1)vis[ans[i]]=1;
	set<int>se;
	for(int i=0;i<n;i++)if(!vis[i])se.insert(i);
	vector<Q>a;
	for(int i=0;i<n;i++){
		if(ans[i]==-1){
			a.push_back({i,mn[i]});
		}
	}
	sort(a.begin(),a.end());
	for(Q i:a){
		set<int>::iterator it=se.upper_bound(mn[i.i]);
		ans[i.i]=*it;
		se.erase(it);
	}
	return ans;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
0 1
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50

0 1
8
4 3 7 0 1 2 6 5

0 1
6
0 1 3 2 4 5
*/