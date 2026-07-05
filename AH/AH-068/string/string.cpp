#include<bits/stdc++.h>
#define ll long long
#define N 205
using namespace std;
int n,k,ans=1e9;
string s,ret;
int check(string t,int node){
	bool falg=0;
	for(int i=0;i<node-n+1;i++){
		bool ls=1;
		for(int j=0;j<n;j++)
		if(t[i+j]!=s[j]) {ls=0;break;}
		if(ls==1) {falg=1;break;}
	}
	if(falg==0) return 0;
	int num=0;
	for(int i=0;i<node;i++){
		string st="";
		for(int j=i;j<node;j++){
			st+=t[j];
			if(st<s) num++;
		}
	}
	if(num==k) {ans=node;ret=t;}
	return 0;
}
void dfs(int node,string t){
	node++;
	if(node>=16||node>=ans) return;
	check(t+"0",node);
	check(t+"1",node);
	dfs(node,t+"0");
	dfs(node,t+"1");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(c>=1&&c<=3){
			ans=1e9;
			dfs(0,"");
			if(ans==1e9) cout<<"Impossible"<<endl;
			else cout<<ret<<endl;
			continue;
		}
		if(c>=4&&c<=6){
			if(n*(n+1)/2>k) cout<<"Impossible"<<endl;
			
		}
	}
	return 0;
}
