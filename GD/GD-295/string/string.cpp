#include<bits/stdc++.h>
using namespace std;
string s;
string t;
int k;
string ans;
void check(int n){
//	cout<<"aaa"<<'\n';
	string x=t.substr(1,n);
//	cout<<x<<'\n';
	int cnt=0;
	for(int l=0;l<n;l++){
		for(int r=l+1;r<=n;r++){
			string a=x.substr(l,r-l);
//			cout<<a<<'\n';
			if(a<s) cnt++;
		}
	}
	if(cnt==k) ans=min(ans,x);
}
void dfs(int d,bool isk){
	if(d>15) return;
	if(isk==1) check(d-1);
	t[d]='0';
	dfs(d+1,0||isk);
	t[d]='1';
	dfs(d+1,0||isk);
	if(isk==1) return;
	for(int i=d;i<d+s.size();i++){
		t[i]=s[i-d]; 
	}
	dfs(d+s.size(),1);
	for(int i=d;i<d+s.size();i++){
		t[i]='0'; 
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	t="0000000000000000000000000000000000000";
	while(T--){
		int n;
		cin>>n>>k>>s;
		ans="zzzzzzzzzzzzzzzz";
		dfs(1,0);
//		t="010";
//		check(2);
		if(ans!="zzzzzzzzzzzzzzzz") cout<<ans<<'\n';
		else cout<<"Impossible\n";
	}
}
