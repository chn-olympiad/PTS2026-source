#include<bits/stdc++.h>
using namespace std;
const int N=30;
int n,kk,c[N],d[N];
string s;
bool f=0;
bool check(int m){
	bool fl=0;
	int cnt=0;
	for(int i=1;i<=m;i++){
		fl=1;
		for(int j=0;j<s.size();j++){
			if(c[i+j]!=s[j]-'0'){
				fl=0;
				break;
			}
		}
		if(fl) break;
	}
	if(!fl) return 0;
//	for(int i=1;i<=m;i++) cout<<c[i];
//	cout<<"--";
	for(int j=1;j<=m;j++){
		for(int l=j;l<=m;l++){
			int flag=-1;
			for(int p=0;p<min(l-j+1,n);p++){
				if(s[p]-'0'>c[j+p]){
					flag=1;
					break;
				}
				else if(s[p]-'0'<c[j+p]){
					flag=0;
					break;
				}
			}
			if(flag==-1){
				flag=(n>l-j+1?1:0);
			}
			if(flag) cnt++;
		}
	}
//	cout<<cnt<<"\n";
	if(cnt==kk) return 1;
	return 0;
}
void dfs(int x,int m){
	if(x>m){
		if(check(m)){
			for(int i=1;i<=m;i++) cout<<c[i];
			cout<<"\n";
			f=1;
		}
		return;
	}
	for(int i=0;i<=1;i++){
		c[x]=i;
		if(!f) dfs(x+1,m);
	}
}
void solve1(){
	cin>>n>>kk;
	cin>>s;
	for(int i=n;i<=15;i++){
		dfs(1,i);
	} 
	if(!f) cout<<"Impossible\n";
	f=0;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		if(c<=3) solve1();
//		else if(c<=6) solve2();
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000*/
