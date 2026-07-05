#include<bits/stdc++.h>
using namespace std;
const int N=25;
int T,n,k;
int a[N];
string ans="";
string s;
void check(int dp){
	string b="",str="";
	for(int i=1;i<=dp;i++)b+=char(a[i]+'0');
	int fl=0;
	for(int i=0;i+(int)s.size()-1<dp;i++){
		int flag=1;
		for(int k=i;k<i+(int)s.size();k++)if(b[k]!=s[k-i])flag=0;
		if(flag)fl=1;
	}
	int js=0;
	for(int i=0;i<dp;i++){
		str="";
		for(int j=i;j<dp;j++){
			str+=b[j];
			if(str<s)js++;
		}
	}
	if(js==k&&fl){if(ans==""||b.size()<ans.size())ans=b;}
}
void dfs(int dp){
	check(dp-1);
	if(ans!="")return;
	if(dp>15)return;
	a[dp]=0;
	dfs(dp+1);
	a[dp]=1;
	dfs(dp+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>T>>T;
	while(T--){
		cin>>n>>k;
		ans="";
		cin>>s;
		dfs(1);
		cout<<(ans.size()?ans:"Impossible")<<'\n';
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


*/