#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
namespace DYC{

const int N=3e4+5;

int L[N],R[N],c[N],vis[N];
vector<int>tmp[N];

void Init(int c,int t){return ;}
vector<int>Perm(int n){
	vector<int>ret(n,-1);
	set<array<int,2>>st;
    for(int i=0;i<n;i++){
        L[i]=R[i]=c[i]=vis[i]=0;
        tmp[i].clear();
    }
    n--,c[n]=n+1;int pos=n;
	for(int i=n-1;i>=0;pos=i--)
		if(c[i]=query(0,i),c[i]==0)break;
	for(int i=pos,lst=0,now=0;i<=n;i++,lst=now){
		now=c[i];
		if(now!=lst){
			ret[i]=lst,vis[lst]=1;
			for(int p=lst+1;p<now;p++)R[p]=i;
		}
	}
	for(int i=pos,lst=0,now=0;i>=0;i--,lst=now){
		now=i==0?n+1:query(i,n);
		if(now!=lst){
			ret[i]=lst,vis[lst]=1;
			for(int p=lst+1;p<now;p++)L[p]=i;
		}
	}
	for(int i=0;i<=n;i++)if(!vis[i])
		tmp[L[i]].push_back(i);
	for(int i=0;i<=n;i++){
		for(int p:tmp[i])st.insert({R[p],p});
		if(ret[i]==-1){
			auto it=st.begin();
			ret[i]=(*it)[1],st.erase(it);
		}
	}
	return ret;
}}

void init(int c,int t){return DYC::Init(c,t);}
vector<int>perm(int n){return DYC::Perm(n);}

