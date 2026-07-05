#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int id;
void init(int c, int t) {
	id=c;
	return;
}
vector<int> perm(int n) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	map<int,int> vis[30005];
	vector<int> ans(n);
	int l=0,r=n-1,p0=0,nw=1,ns=0,fl=0,ft=2;
	if (id==9 || id==10) {
		r=l-1;
	}
	while (l<=r){
		int mid=l+r>>1,k=query(0,mid);
		vis[0][mid]=k;
		if (k){
			p0=mid;
			r=mid-1;
			ns=k;
		}else{
			l=mid+1;
		}
//		cout<<l<<" "<<r<<"111"<<endl;
	}
	set<int> pt;
	l=r=p0;
	if (ns==1){
		fl=1;
	}
	ns=1;
	while (nw<n){
//		cout<<l<<" "<<r<<" "<<nw<<" "<<ns<<endl;
		if (nw<ns){
//			cout<<nw<<" "<<"asdfsdfsd"<<endl;
			ans[*pt.begin()]=nw;
			pt.erase(pt.begin());
			nw++;
			continue;
		}
		if (nw>=ft){
			int k=0;
			if (n-r>l){
				if (vis[l].count(n-1)){
					k=vis[l][n-1];
				}else{
					vis[l][n-1]=k=query(l,n-1);
				}
				if (k==nw){
					fl=0,ft++;
				}else{
					fl=1,ft=k;
				}
//				cout<<191919139123912<<endl;
			}else{
				if (vis[0].count(r)){
					k=vis[0][r];
				}else{
					vis[0][r]=k=query(0,r);
				}
				if (k==nw){
					fl=1,ft++;
				}else{
					fl=0,ft=k;
				}
			}
//			cout<<ft<<"adasdasd"<<endl;
		}
		int ct=0;
		while (ns==nw && nw<n){
//			cout<<l<<" "<<r<<" "<<ns<<" "<<nw<<" "<<fl<<"PPP"<<endl;
			int k=(fl?r+1:l-1);
			if (fl){
				if (vis[l].count(k)){
					ns=vis[l][k];
				}else{
					vis[l][k]=ns=query(l,k);
				}
				r++;
			}else{
				if (vis[k].count(r)){
					ns=vis[k][r];
				}else{
					vis[k][r]=ns=query(k,r);
				}
				l--;
			}
			ct++;
			if (ns>nw){
				ans[k]=nw;
				nw++;
				break;
			}else{
				pt.insert(k);
			}
		}
	}
	return ans;
}
/*
g++ D:\GD-389\perm\grader.cpp D:\GD-389\perm\perm.cpp -o D:\GD-389\perm -std=gnu++14 -O2 -static
D:\GD-389\perm\perm.exe
0 1
6
4 2 3 5 0 1

*/
