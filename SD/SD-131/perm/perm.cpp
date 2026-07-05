#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int N=3e4+5;
int n,qu[N],mn[N],qn[N];
bool vis[N];
vector<int>vec,s[N];
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	vector<int>res(n,0);
	int p=0;
	for(int i=n-2;i>=0;i--){
		qu[i]=query(0,i);
		if(qu[i]==0){
			p=i+1;
			break;
		}
	}
	res[p]=0;
	for(int i=p+1;i<n;i++){
		if(!qu[i]) qu[i]=query(0,i);
		if(qu[i]>qu[i-1]) vis[qu[i-1]]=1,res[i]=qu[i-1];
		else s[qu[i]].emplace_back(i);
	}
	qn[p]=query(p,n-1);
	for(int i=p-1;i>=0;i--){
		qn[i]=query(i,n-1);
		if(qn[i]>qn[i+1]) vis[qn[i+1]]=1,res[i]=qn[i+1];
		else s[qn[i]].emplace_back(i);
	}
	int k=1;
//	cout<<cnt;
	for(int i=0;i<n;i++){
		for(int j:s[i]){
			while(vis[k]) k++;
			vis[k]=1; 
//			cout<<j<<' '<<k<<'\n';
			res[j]=k;
		}
	}
	for(int i=0;i<n;i++){
		vis[i]=qu[i]=qn[i]=0; 
		s[i].clear();s[i].resize(0);
	}
	return res;
}
