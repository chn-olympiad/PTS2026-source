#include <bits/stdc++.h>
using namespace std;
int c,T,n,K,m;
string s,t;
bool flag;
void solve(int x){
	t=' ';
	for(int i=m;i>=1;i--){
		if(x&1)t[i]='1';
		else t[i]='0';
		if(x)x>>=1;
	}
}
bool check1(){
	bool f;
	for(int i=1;i<=m-n+1;i++){
		f=1;
		for(int j=i,k=1;k<=n;j++,k++){
			if(t[j]!=s[k]){
				f=0;
				break;
			}
		}
		if(f)return 1;
	}
	return 0;
}
bool check2(){
	string st;
	int cnt=0;
	for(int i=1;i<=m;i++){
		st=' ';
		for(int j=i;j<=m;j++){
			st+=t[j];
			if(st<s)cnt++;
			else break;
		}
	}
	return cnt==K;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>K>>s;
		s=' '+s;
		flag=0;
		for(m=n;m<=15&&!flag;m++){
			for(int i=0;i<(1<<m);i++){
				solve(i);
				if(!check1()||!check2())continue;
				flag=1;
				for(int j=1;j<=m;j++)cout<<t[j];
				cout<<'\n';
				break;
			}
		}
		if(!flag)cout<<"Impossible"<<'\n';
	}
	return 0;
}
