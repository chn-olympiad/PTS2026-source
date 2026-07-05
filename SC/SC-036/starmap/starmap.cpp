#include<bits/stdc++.h>
#include "starmap.h"
//#include "grader.cpp"
using namespace std;
using ll=long long;
const int N=5e4+5;
int n;
int d[N];
void init(int c, int t) {
    return;
}
bool chs[N];
int rea[N],cnt=0;
int e[8][8];
void ch(){
	
}
vector<int>ps;
void dfs(int t){
	if(t>cnt){
		return ;
	}
}
void starmap(int n, int m, int k, int p, vector<int> u,
    vector<int> v) {
    for(int i=1;i<=n;i++){
    	d[i]=0;
	}
	for(int i=0;i<m;i++)d[u[i]]++,d[v[i]]++;
	ll ans=1ll*n*(n-1)/2;
	int p0=0,p1=0;
	if(n&1)p0=n,p1=0;
	else p0=0,p1=n;
	int pt=0;
	for(int i=1;i<=n;i++){
		pt+=d[i]%2==0;
	}
	if(k&1)ans-=(abs(pt-p0)+1)/2,cerr<<p0<<" "<<pt<<" "<<k<<" "<<ans<<"GJ\n";
	else{
//		cerr<<p0<<" "<<pt<<" "<<k<<" "<<ans<<"\n";
//		int res=1e9;
//		for(int x=pt;;x-=k){
//			res=min(res,(abs(x-p0)+1)/2);
//			if(x<0)break;
//		}
//		for(int x=pt;;x+=k){
//			res=min(res,(abs(x-p0)+1)/2);
//			if(x>=n)break;
//		}
//		ans-=res;
	}
	report(ans);
}