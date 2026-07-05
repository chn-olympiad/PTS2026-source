#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=3e4+666;
struct node{
	int id,x;
	bool operator <(node c1)const{
		return x>c1.x;
	}
}a[N];
bool vis[N];
std::vector<int> perm(int n) {
	vector<int>res(n,0);
	for(int i=0;i<n;++i){
		a[i].id=i;
		a[i].x=0;
		vis[i]=0;
	}
	int l=1,r=n-1,lst=n;
	while(l<=r){
		int x=query(l,r);
		if(x==lst){
			a[l-1].x=lst+1;
			l++;
			continue;
		}
		if(x==0){
			res[l-1]=0;
			vis[0]=1;
			l--;
			r--;
			break;
		}
		// if(x>lst)cerr<<"???\n";
		res[l-1]=x;
		vis[x]=1;
		l++;
		lst=x;
	}
    int L=l;l=0;
    if(L<=r){
        lst=n;
    }
    // cerr<<L<<"~"<<r<<"\n";
	while(L<=r){
		int x=query(l,r);
		if(x==lst){
			a[r+1].x=lst+1;
			r--;
			continue;
		}
		// if(x>lst)cerr<<"!!!\n";
		res[r+1]=x;
		vis[x]=1;
		r--;
		lst=x;
	}
	sort(a,a+n);
	int now=n-1;
	for(int i=0;i<n&&a[i].x!=0;++i){
        // cerr<<a[i].id<<":"<<a[i].x<<"\n";
		while(vis[now])--now;
		res[a[i].id]=now;
		now--;
	}
	// for(int i=0;i<n;++i)cerr<<res[i]<<" ";
	return res;
}
