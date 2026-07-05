#include<bits/stdc++.h>
#include"perm.h"
#define ll long long
using namespace std;
const int N=5e4+10;
mt19937 rnd(367663'495469'571247ll);

int C;
void init(int c,int t){
	C=c;
    return;
}

vector<int> vec;
int a[N],b[N];
bool vis[N];
queue<int> rb;

namespace xz1{
inline void solve(int n){
	a[0]=1;vis[0]=1;
	for(int i=1;i<n;++i){
		a[i]=query(0,i);
		if(a[i]>a[i-1]){
			vec[i]=a[i-1];
			vis[a[i-1]]=1;
		}
	}
	for(int i=0;i<n;++i){
		if(!vis[i]) rb.push(i);
	}
	for(int i=1;i<n;++i){
		if(!vec[i]){
			vec[i]=rb.front();
			rb.pop();
		}
	}
	// for(int t:vec) cout<<t<<' ';
	return;
}
}

inline int get0(int n){
	int l=0,r=n-1;
	while(l+1<r){
		int mid=(l+r)/2;
		if(query(l,mid)) r=mid;
		else l=mid+1;
	}
	if(l<r&&query(l,l)) return l;
	return r;
}

queue<int> qa,qb;
set<int> em,nem;
int tr[N];
vector<int> perm(int n){
	vec.clear();vec.resize(n);
	for(int i=0;i<n;++i) vis[i]=0;
	for(int i=0;i<n;++i) a[i]=b[i]=0;

	if(9<=C&&C<=10){
		xz1::solve(n);
		return vec;
	}

	a[n-1]=n;
	int pos0=n-1;
	while(a[pos0]){
		--pos0;
		a[pos0]=query(0,pos0);
	}
	++pos0;
	b[0]=n;
	for(int i=1;i<=pos0;++i){
		b[i]=query(i,n-1);
	}

	tr[0]=pos0;
	vis[0]=1;
	for(int i=pos0-1;i>=0;--i){
		if(b[i]>b[i+1]){
			vec[i]=b[i+1];
			vis[b[i+1]]=1;
			qa.push(b[i+1]);
			tr[b[i+1]]=i;
		}
	}
	qa.push(30001);tr[30001]=-1;
	for(int i=pos0+1;i<n;++i){
		if(a[i]>a[i-1]){
			vec[i]=a[i-1];
			vis[a[i-1]]=1;
			qb.push(a[i-1]);
			tr[a[i-1]]=i;
		}
	}
	qb.push(30002);tr[30002]=n;
	
	for(int i=0;i<n;++i){
		if(!vis[i]) rb.push(i);
	}
	for(int i=0;i<n;++i){
		if(i!=pos0&&!vec[i]) em.insert(i);
		else nem.insert(i);
	}

	// for(int t:vec) cout<<t<<' ';
	// cout<<'\n';

	while(!qa.empty()||!qb.empty()){
		if(!qa.empty()&&(qb.empty()||qa.front()<qb.front())){
			// cout<<1<<' ';
			int nxt=(*nem.upper_bound(tr[qa.front()]));
			while(!rb.empty()&&rb.front()<qa.front()){
				auto tt=em.upper_bound(nxt);
				int r=(*tt);em.erase(tt);
				vec[r]=rb.front();
				rb.pop();
			}
			qa.pop();
		}else{
			// cout<<2<<' ';
			int lst=(*prev(nem.lower_bound(tr[qb.front()])));
			while(!rb.empty()&&rb.front()<qb.front()){
				auto tt=prev(em.lower_bound(lst));
				int l=(*tt);em.erase(tt);
				vec[l]=rb.front();
				rb.pop();
			}
			qb.pop();
		}
	}
	nem.clear();

	// for(int t:vec) cout<<t<<' ';
	// cout<<'\n';
    return vec;
}
/*
g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -Wall -Wextra -fsanitize=address,undefined
recoll
*/