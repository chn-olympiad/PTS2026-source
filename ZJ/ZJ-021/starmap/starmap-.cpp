#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int ID;
void init(int _ID,int Ca){
	ID=_ID;
	return;
}
int n,m,k,p;
int du[505],d[505];
void starmap(int N,int M,int K,int P,vector<int>U,vector<int>V){
	n=N,m=M,k=K,p=P;
	for(int i=1;i<=n;i++) du[i]=0;
	for(int i=0;i<m;i++) du[U[i]]++,du[V[i]]++;
	int al=n*(n-1)/2,res=al;
	for(int i=1;i<=n;i++) d[i]=n-1;
	if(k&1){
		int cnt=0;
		for(int i=1;i<=n;i++){
			if((n-1-du[i])%2==0) cnt+=n-1,d[i]=n-1;
			else cnt+=n-2,d[i]=n-2;
		}
		res=min(res,cnt/2);
	}
	if((k*(k-1)/2)%2==0&&(res-m)&1){
		res--;
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
	}
	int flag=1;
	for(int i=1;i<=n;i++) if(du[i]%2==0){flag=0;break;}
	if(n%2==0&&(k*(k-1)/2)%2==0&&(n*(n-1)/2-m)%2==1&&flag){
		res-=2;
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
		for(int i=1;i<=n;i++) if(d[i]>=2){d[i]-=2;break;}
	}
	int cc=0;
	for(int i=1;i<=n;i++) cc+=d[i];
	assert(cc%2==0&&cc/2==res);
	report(res);
}