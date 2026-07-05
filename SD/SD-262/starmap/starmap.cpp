#include "starmap.h"
#include <bits/stdc++.h>

//#define int long long
//#define ll long long
//#define pii pair<int,int>
//#define fi first
//#define se second
#define pb emplace_back
//#define piii pair<int,pair<int,int>>

using namespace std;

const int N=510,mod=998244353;

int dag[N];

void init(int c, int t){
	return ; 
}

void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	int e=0,t=0,q=0;
	memset(dag,0,sizeof dag);
	for(int i=0;i<m;i++){
		int u1=u[i],v1=v[i];
		dag[u1]^=1;dag[v1]^=1;
	}
//	vector<int>op;
//	op.clear();
//	for(int i=1;i<=k;i++)
//	op.pb(i);
	e=n*(n-1)/2;t=0;q=(e-m)&1;
	int b=(n-1)&1;//这个限制p很特殊啊感觉
	for(int i=1;i<=n;i++){
		if(b!=dag[i])t++;
	}
	int o=k%4;//每两次操作是一个异或后是两个点的对应边的异或 
	if(o==2){
//		cout<<e<<endl;
		report(e); 
	}
	if(o==0){
		int ui=e-q;
		report(ui);
	}
	if(o==3){
		int ooo=e-t/2;
		report(ooo);
	}
	if(o==1){
		int ans=0;
//		q=q^1;
		if(t==0){
			if(q)ans=3;
			else ans=0;
		} 
		else{
			int o1=(t/2)&1,o2=q;
			if(o1!=o2)ans=(t/2)+1;
			else ans=t/2;
		}
		ans=e-ans;
		report(ans);
	}
//	invert(op);
}
