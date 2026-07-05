#include<string>
#include<cstdio>
#include<iostream>
using namespace std;
int n,k,c,t;
string s,b0="0",b1="1";
bool chk(string str,int l){
	int f=0;
	for(int i=0;i+n-1<l;i++){
		if(str.substr(i,n)==s){
			f=1;
			break;
		}
	}
	if(f==0) return 0;
	int cnt=0;
	for(int len=1;len<=l;len++){
		for(int i=0;i+len-1<l;i++){
			if(str.substr(i,len)<s){
				cnt++;
			}
		}
	}
	if(cnt==k){
		return 1;
	}else{
		return 0;
	}
}
bool fdout(int l){
	string str;
	for(int now=0;now<(1<<l);now++){
		str="";
		for(int i=0;i<l;i++){
			if((now>>i)&1) str+=b1;
			else str+=b0;
		}
		if(chk(str,l)){
			cout<<str<<'\n';
			return 1;
		}
	} 
	return 0;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	for(int i=n;i<=15;i++){
		if(fdout(i)){
			return ;
		}
	}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		solve();
	}
	return 0;
}
