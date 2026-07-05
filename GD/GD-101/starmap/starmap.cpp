#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
int n,b[507][507];
int a[507][507],deg[507];
void work(){
	for(int i=2;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(a[i][j]){
				b[i][j]=1;
				a[i][j]^=1;
				a[1][i]^=1;
				a[1][j]^=1;
			}
		}
	}
	int lst=0;
	for(int i=2;i<=n;i++){
		if(a[1][i]){
			if(!lst) lst=i;
			else{
				b[lst][i]^=1;
				lst=0;
			}
		}
	}
	for(int i=2;i<=n;i++){
		for(int j=i+1;j<=n;j++){
			if(b[i][j]){
				invert({1,i,j});
			}
		}
	}
}
void starmap(int N, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	n=N;
	for(int i=1;i<=n;i++) deg[i]=n-1;
	for(int i=0;i<m;i++) deg[u[i]]--,deg[v[i]]--;
	int cnt=0,ans=0;
	for(int i=1;i<=n;i++) cnt+=(deg[i]&1);
	if(k%4==0||k%4==1){
		int h=n*(n-1)/2-m;
		if(k%4==1) ans+=cnt/2;
		if(h%2!=ans%2){
			ans+=(h-ans)%2;
			if(k%4==1&&cnt==0) ans+=2;
		}
	}
	if(k%4==3){
		ans+=cnt/2;
	}
	ans=n*(n-1)/2-ans;
	report(ans);
	if(k==3){
		for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=(i!=j),b[i][j]=0;
		for(int i=0;i<m;i++) a[u[i]][v[i]]=a[v[i]][u[i]]=0;
		work();
	}
}
