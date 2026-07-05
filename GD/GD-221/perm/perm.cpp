#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

#define LL long long

const int N=3e5+5;

bool A[N];
int B[N],C[N];

int query(int l,int r);

void init(int c,int t){
	return ;
}

vector<int> perm(int n){
	vector<int> ans;
	multiset<int> rs;
	ans.clear();rs.clear();
	for(int i=0;i<n;i++){
		ans.push_back(-1);
		A[i]=0;B[i]=C[i]=-1;
	}
	int m=query(0,n-2),k=0,p=0;
	ans[n-1]=m;k=m;
	m=query(1,n-1);
	ans[0]=m;p=m;
	A[k]=1;A[p]=1;
	B[1]=p;C[n-2]=k;
	for(int i=2;i<n;i++){
		if(p==0||(p==1&&A[0]))break;
		m=query(i,n-1);
		B[i]=m;
		if(m<p){
			ans[i-1]=m;
			A[m]=1;
			p=m;
		}
	}
	for(int i=n-3;i>=0;i--){
		if(k==0||(k==1&&A[0]))break;
		if(ans[i]==-1){
			m=query(0,i);
			C[i]=m;
		}
		if(m<k){
			ans[i+1]=m;
			A[m]=1;
			k=m;
		}
	}
	for(int i=n-1;i>=0;i--){
		if(!A[i])rs.insert(i);
	}
	m=rs.size();
	for(int i=1;i<n-1;i++){
		if(ans[i]==0||ans[i]==1)break;
		if(ans[i]!=-1)continue;
		auto u=rs.lower_bound(B[i]);
		int tr=(*u);
		ans[i]=tr;A[tr]=1;
		rs.erase(u);
	}
	for(int i=n-2;i>=1;i--){
		if(ans[i]==0||ans[i]==1)break;
		if(ans[i]!=-1)continue;
		auto u=rs.lower_bound(C[i]);
		int tr=(*u);
		ans[i]=tr;A[tr]=1;
		rs.erase(u);
	}
	for(int i=0;i<n;i++){
		if(ans[i]==1||ans[i]==0){
			k=i;break;
		}
	}
	for(int i=n-1;i>=0;i--){
		if(ans[i]==1||ans[i]==0){
			p=i;break;
		}
	}
	for(int i=k+1,j=2;i<=p-1;i++){
		if(ans[i]!=-1)continue;
		while(A[j]&&j<n){
			j++;
		}
		ans[i]=j;A[j]=1;
	}
	return ans;
}
