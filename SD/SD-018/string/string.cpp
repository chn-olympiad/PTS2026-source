/*
By JuRuoOIer
Win@2026SX_Day1#AK!
Can I AK for real?
*/
// D1T2
// exp. 30 / 1~3 : O(n^2 * 2^n) / 4~6 : O(nk)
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
#define ll long long
#define ull unsigned long long
#define lf double
#define ld long double
using namespace std;
void file(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}
ll c,T,n,m,dp[2010][2010],lstx[2010][2010],lsty[2010][2010];
string s;
bool check(string t){
	bool flg=0;
	for(int i=0;i<=t.length()-s.length();i++){
		if(t.substr(i,s.length())==s){
			flg=1;
			break;
		}
	}
	if(!flg){
		return 0;
	}
	ll cnt=0;
	for(int i=0;i<t.length();i++){
		for(int j=1;i+j<=t.length();j++){
			if(t.substr(i,j)<s){
				cnt++;
			}
			else{
				break;
			}
		}
	}
	return cnt==m;
}
void subA(){
	for(int i=s.length();i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			string tmp="";
			for(int k=0;k<i;k++){
				tmp+=(bool(j&(1<<k)))+'0';
			}
			if(check(tmp)){
				cout<<tmp<<endl;
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
void subB(){
	if(n==1){
		if(m){
			cout<<"Impossible\n";
		}
		else{
			cout<<"0\n";
		}
		return ;
	}
	memset(dp,-1,sizeof(dp));
	memset(lstx,-1,sizeof(lstx));
	memset(lsty,-1,sizeof(lsty));
	lstx[0][0]=lsty[0][0]=0;
	ll v=0,p=0;
	for(int i=1;v<=m;i++){
		p=i;
		if(i<n){
			v+=i;
		}
		else{
			v+=n-1;
		}
		for(int j=0;j<v;j++){
			dp[i][j]=dp[i-1][j];
			lstx[i][j]=lstx[i-1][j];
			lsty[i][j]=lsty[i-1][j];
		}
		for(int j=v;j<=m;j++){
			if(lstx[i][j-v]!=-1&&(lstx[i-1][j]==-1||dp[i-1][j]>dp[i][j-v]+i+1)){
				dp[i][j]=dp[i][j-v]+i+1;
				lstx[i][j]=i;
				lsty[i][j]=j-v;
			}
			else{
				dp[i][j]=dp[i-1][j];
				lstx[i][j]=lstx[i-1][j];
				lsty[i][j]=lsty[i-1][j];
			}
		}
	}
	ll x=0;
	for(int i=p;i>=n;i--){
		if(dp[i][m]!=-1){
			if(x==0||dp[i][m]<dp[x][m]){
				x=i;
			}
		}
	} 
	if(lstx[x][m]<n){
		cout<<"Impossible\n";
		return ;
	}
	ll y=m;
	while(x){
		ll nx=lstx[x][y],ny=lsty[x][y];
		x=nx;y=ny;
		for(int i=0;i<x;i++){
			cout<<0;
		}
		if(lstx[x][y])cout<<1;
	}
	cout<<endl;
}
int main(){
	file();
	ios::sync_with_stdio(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>m>>s;
		if(c>=4&&c<=6){
			subB();
			continue;
		}
		subA();
	}
	return 0;
}
//Seeing the world in the normal way, you'll see common theories; turning it upside down, you'll see the fact.
