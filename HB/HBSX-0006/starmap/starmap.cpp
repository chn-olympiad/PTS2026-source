#include"starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=505;int deg[N];bool book[N][N];
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v) {
	for(int i=0;i<n;i++)deg[i]=0;
	for(int i=0;i<m;i++) {
		deg[u[i]-1]++;deg[v[i]-1]++;
	}
	int ans=0;
	for(int i=0;i<n;i++) {
		if(k%2==0)	ans+=n-1;
		else		ans+=n-1-((n-1-deg[i])&1);
	}
	ans/=2;
	if(k%2==0) {
		if(k>2) {
			if(n*(n-1)/2%2!=m%2)ans--;
		}
	}
	else {
		if(k>3) {
			int cnt=(ans-m)&1;
			if(cnt%2==1) {
				if(ans==n*(n-1)/2)ans-=3;else ans--;
			}
		}
	}
	report(ans);return;
}
