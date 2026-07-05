#include<bits/stdc++.h>
using namespace std;
int n,k;
string s;
string result="";
int sz=1000;
void dfs(string s){
	int ns=s.size();
	if(ns>=sz){
		return ;
	}
	string str1="0"+s;
	int ks=0;
	for(int i=0;i<=ns;i++){
		for(int j=i;j<=ns;j++){
			string st=str1.substr(i,j);
			if(st<s){
				ks++;
			}
		}
	}
	if(ks==k){
		int s_sz=str1.size();
		if(s_sz<sz){
			sz=s_sz;
			result=str1;
		}
		return ;
	}
	string str2=s+"0";
	ks=0;
	for(int i=0;i<=ns;i++){
		for(int j=i;j<=ns;j++){
			string st=str2.substr(i,j);
			if(st<s){
				ks++;
			}
		}
	}
	if(ks==k){
		int s_sz=str2.size();
		if(s_sz<sz){
			sz=s_sz;
			result=str2;
		}
		return ;
	}
	string str3="0"+s;
	ks=0;
	for(int i=0;i<=ns;i++){
		for(int j=i;j<=ns;j++){
			string st=str3.substr(i,j);
			if(st<s){
				ks++;
			}
		}
	}
	if(ks==k){
		int s_sz=str3.size();
		if(s_sz<sz){
			sz=s_sz;
			result=str3;
		}
		return ;
	}
	string str4=s+"1";
	ks=0;
	for(int i=0;i<=ns;i++){
		for(int j=i;j<=ns;j++){
			string st=str4.substr(i,j);
			if(st<s){
				ks++;
			}
		}
	}
	if(ks==k){
		int s_sz=str4.size();
		if(s_sz<sz){
			sz=s_sz;
			result=str4;
		}
		return ;
	}
	dfs(str1);
	dfs(str2);
	dfs(str3);
	dfs(str4);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		sz=1000;
		result="";
		cin>>n>>k;
		cin>>s;
		if(s=="0"){
			cout<<"Impossible \n";
			continue;
		}
		dfs(s);
		if(sz==1000 && result==""){
			cout<<"Impossible \n";
			continue;
		}
		cout<<result<<"\n";
	}
	return 0;
} 
