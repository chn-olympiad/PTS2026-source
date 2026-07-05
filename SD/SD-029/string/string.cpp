#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,k;
int flag;
string s,ss,kong;
bool check1(int len,string tt){
	string ct=kong;
	for(int i=0;i<len;i++){
		ct=kong;
		for(int j=0;j<n;j++){
			if(i+j>=len)continue;
			ct+=tt[i+j];
		}
		if(ct==s)return 1;
	}
	return 0;
}
bool check2(int len,string tt){
	string ct=kong;
	int num=0;
	for(int i=0;i<len;i++){
		ct=kong;
		for(int j=i;j<len;j++){
			ct+=tt[j];
			if(ct<s)num++;
		}
	}
	if(num==k)return 1;
	else return 0;
}
void dfs(int len,string tt){
	if(len==15||flag==1)return ;
	if(check1(len+1,tt+'0')&&check2(len+1,tt+'0')){
		cout<<(tt+'0')<<"\n";
		flag=1;
		return ;
	}
	dfs(len+1,tt+'0');
	if(check1(len+1,tt+'1')&&check2(len+1,tt+'1')){
		cout<<(tt+'1')<<"\n";
		flag=1;
		return ;
	}
	dfs(len+1,tt+'1');
}
void slove1(){
	while(t--){
		cin>>n>>k;
		cin>>s;
		flag=0;
		dfs(0,kong);
		if(flag==0){
			cout<<"Impossible"<<"\n";
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>c>>t;
	if(c>=1&&c<=3){
		slove1();
		return 0;
	}
	return 0;
}
