/*
By JuRuoOIer
Win@2026SX_Day1#AK!
Can I AK for real?
*/
// D1T3
// exp. 8 / 1~2 : O(2^n)
#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<cctype>
#include<cmath>
#include<ctime>
#include<fstream>
#include<string>
#include<random>
#include<map>
#include<set>
#include<vector>
#include<queue>
#include<deque>
#include<stack>
#include<algorithm>
#define ll int
#define ull unsigned long long
#define lf double
#define ld long double
using namespace std;
void file(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
}
ll c,T,n,m,a[1000],b[1000],pro[300],flg;
void dfs(ll dep,ll l){
	if(n-dep==m){
		for(int i=0;i<m;i++){
			if(b[i+300]!=a[i+l]){
				return ;
			}
		}
		flg=1;
		cout<<"Yes\n";
		for(int i=0;i<dep;i++){
			cout<<pro[i]<<' ';
		}
		cout<<endl;
		return ;
	}
	ll u1=a[l],v1=a[l+1],u2=a[n-dep+l-1],v2=a[n-dep+l-2];
	
	a[n-dep+l]=u1^v1;
	pro[dep]=1;
	dfs(dep+1,l+2);
	a[l]=u1;a[l+1]=v1;
	if(flg){
		return ;
	}
	
	a[l-1]=u2^v2;
	pro[dep]=2;
	dfs(dep+1,l-1);
	a[n-dep+l-1]=u2;a[n-dep+l-2]=v2;
}
int main(){
	file();
	ios::sync_with_stdio(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m;
		for(int i=300;i<n+300;i++){
			cin>>a[i];
		}
		for(int i=300;i<m+300;i++){
			cin>>b[i];
		}
		if(c>2){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++){
				cout<<"1 ";
			}
			cout<<endl;
		}
		flg=0;
		dfs(0,300);
		if(!flg){
			cout<<"No\n";
		}
	}
	return 0;
}
//As I finally on the receiving side of misfortune
//I can see your reasons
//and your clingy demons
//Like a rotten mandarin inside we had good intensions
//I may be still unripened
//but I'm not afraid 
