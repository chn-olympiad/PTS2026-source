#include<bits/stdc++.h>
using namespace std;
int Tid,T,n,k,fs;
string s,t,f;
bool F(string a,string b){
	for(int i=0;i<min(a.size(),b.size());i++)if(a[i]<b[i])return 1;
		else if(a[i]>b[i])return 0;
	return a.size()<b.size(); 
}
void check(){
	int m=t.size();
	for(int i=0;i<m;i++)if(t.substr(i,n)==s)goto ok;
	return;ok:;
	int cnt=0;
	for(int i=0;i<m;i++)for(int j=i;j<m;j++)if(F(t.substr(i,j-i+1),s))cnt++;
	if(cnt==k)f=t,fs=m;
}
void dfs(int i){
	if(i>=fs)return;
	check();
	t.push_back('0');
	dfs(i+1);
	t.pop_back();
	t.push_back('1');
	dfs(i+1);
	t.pop_back();
}
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>Tid>>T;
	while(T--){
		cin>>n>>k>>s;
		fs=16,dfs(1);
		if(fs==16)cout<<"Impossible\n";
		else cout<<f<<'\n';
	}
}
