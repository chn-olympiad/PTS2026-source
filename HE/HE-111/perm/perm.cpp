//callback? 
#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=30010;
int subtask=1;
vector<int>a;
int q[N],vis[N];
int nl,nr,updl,updr;

int update(int x,int bl=1,int br=1){
	if(bl){
		while(updl>nl){
			updl--;
			if(a[updl]==-1){
				a[updl]=x;
				vis[x]=1;
				return 1;
			}
		}
	}
	if(br){
		while(updr<nr){
			updr++;
			if(a[updr]==-1){
				a[updr]=x;
				vis[x]=1;
				return 1;
			}
		}
	}
	return 0;
}

void init(int c,int t){
	if(c==0) subtask=t^t;
	if(1<=c&&c<=3) subtask=1;
	else if(4<=c&&c<=8) subtask=2;
	else if(9<=c&&c<=10) subtask=3;
	else if(11<=c&&c<=12) subtask=4;
	else if(13<=c&&c<=14) subtask=5;
	else subtask=6;
}

vector<int>perm(int n){
	stack<int>l,r;
	a.clear();
	for(int i=0;i<n;i++) vis[i]=0,q[i]=0,a.push_back(-1);
	int p=0;
	q[n-1]=n;
	for(int i=n-2;i>=0;i--){
		q[i]=query(0,i);
		if(q[i]!=q[i+1]){
			a[i+1]=q[i];
			vis[q[i]]=1;
			if(q[i]!=0) r.push(i+1);
		}
		if(q[i]==0){
			p=i+1;
			break;
		}
	}
	vis[0]=1;
	a[p]=0;
	updl=updr=p;
	q[0]=n;
	for(int i=1;i<=p;i++){
		q[i]=query(i,n-1);
		if(q[i]!=q[i-1]){
			a[i-1]=q[i];
			vis[q[i]]=1;
			l.push(i-1);
		}
	}
	nl=0,nr=n-1;
	if(!l.empty()) nl=l.top();
	if(!r.empty()) nr=r.top();
	int flag=1;
	while(updl-1<=nl){
		if(updl==nl) flag=0;
		if(!l.empty()) l.pop();
		if(l.empty()) break;
		if(flag) updl--;
		nl=l.top();
	}
	flag=1;
	while(updr+1>=nr){
		if(updr==nr) flag=0;
		if(!r.empty()) r.pop();
		if(r.empty()) break;
		if(flag) updr++;
		nr=r.top();
	}
	for(int i=1;i<n;i++){
		if(vis[i]==1) continue;
		if(a[nl]<=a[nr]){
			if(!update(i,1,0)){
				update(i,0,1);
			}
		}else{
			if(!update(i,0,1)){
				update(i,1,0);
			}
		}
		int flag=1;
		while(updl-1<=nl){
			if(updl==nl) flag=0;
			if(!l.empty()) l.pop();
			if(l.empty()) break;
			if(flag) updl--;
			nl=l.top();
		}
		flag=1;
		while(updr+1>=nr){
			if(updr==nr) flag=0;
			if(!r.empty()) r.pop();
			if(r.empty()) break;
			if(flag) updr++;
			nr=r.top();
		}
	}
	return a;
}
