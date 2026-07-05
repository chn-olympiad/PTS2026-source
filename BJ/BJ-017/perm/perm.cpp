#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MX = 3e4 + 7;
void init(int c,int t){
	return;
}
int pre[MX],suf[MX],a[MX];set<int > blank;
bool mark[MX];
int pquery(int l,int r){return query(l - 1,r - 1);}
int findpre(int x,int n){
	int L = 1,R = n,ret = n;
	while(L <= R){
		int mid = L + R >> 1;
		if(pre[mid] > x)ret = mid,R = mid - 1;
		else L = mid + 1;
	}
	return ret;
}
int findsuf(int x,int n){
	int L = 1,R = n,ret = 1;
	while(L <= R){
		int mid = L + R >> 1;
		if(suf[mid] > x)ret = mid,L = mid + 1;
		else R = mid - 1;
	}
	return ret;
}
void solve(int l,int r,int n,int k){
	//if(k != 0)cerr << "solve l = " << l << " r = " << r << " mex = " << k << '\n'; 
	int x1 = pre[r],x2 = suf[l];
	if(x1 != k){
		int pos = findsuf(k,n),nxtmex = min(pre[r],suf[pos]);
		a[pos] = k;blank.erase(pos);
		for(int j = k + 1;j < nxtmex;j++){auto it = blank.upper_bound(pos);a[*it] = j;blank.erase(it);}
		if(nxtmex < n)solve(pos,r,n,nxtmex);
	}
	else{
		int pos = findpre(k,n),nxtmex = min(pre[pos],suf[l]);
		a[pos] = k;blank.erase(pos);
		for(int j = k + 1;j < nxtmex;j++){auto it = blank.upper_bound(l);a[*it] = j;blank.erase(it);}
		if(nxtmex < n)solve(l,pos,n,nxtmex);
	}
}
vector<int > perm(int n){
	for(int i = 1;i <= n;i++){pre[i] = suf[i] = 0;a[i] = -1;mark[i - 1] = false;}
	int pos = 1;
	pre[n] = suf[1] = n;
	for(int i = n - 1;i >= 1;i--){
		pre[i] = pquery(1,i);
		if(pre[i] == 0){pos = i + 1;break;}
	}
	for(int i = 2;i <= pos;i++)suf[i] = pquery(i,n);
	for(int i = 1;i <= n;i++)blank.insert(i);
	a[pos] = 0;blank.erase(pos);
	solve(pos,pos,n,1);
	for(int i = 1;i <= n;i++)if(a[i] != -1)mark[a[i]] = true;
	for(int i = 0;i < n;i++)
		if(!mark[i]){a[*blank.begin()] = i;blank.erase(blank.begin());}
	vector<int > ret;
	for(int i = 1;i <= n;i++)ret.push_back(a[i]);
	return ret;
}