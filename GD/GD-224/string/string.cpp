#include<bits/stdc++.h>
#include<cstdio>
using namespace std;
const int IMAX=2147483647;
int n,k;
string s;
bool fr;
string ans;
bool check(string &t){
	int cnt=0;
	bool fl=false;
	for(int l=0;l<(int)t.size();l++)
		for(int r=l;r<(int)t.size();r++){
			string str=t.substr(l,r-l+1);
			if(str==s) fl=true;
			else if(str<s) cnt++;
		}
	return cnt==k&&fl;
}
void dfs(string t){
	if((int)t.size()==16) return;
	if((int)t.size()>=n){
//		cout<<t<<"\n";
		if(check(t)){
			ans=t;
			fr=true;
			return;
		}
	}
	dfs(t+"0");
	if(fr) return;
	dfs(t+"1");
}
void Solve13()
{
	cin>>n>>k>>s;
	fr=false,ans=" ";
	dfs("");
	if(ans!=" ") cout<<ans<<"\n";
	else cout<<"Impossible\n";
	return;
}
void Solve46()
{
	cin>>n>>k>>s;
	if(n==1||k<(n+2)*(n-1)/2){
		cout<<"Impossible\n";
		return;
	}
	k-=(n+2)*(n-1)/2;
	int m=k/(n-1);
	int minres=IMAX,x;
	for(int i=0;i<=m;i++){
		int tmp=k-i*(n-1),res=i;
		while(tmp){
			int x1=((int)sqrt(8*tmp+1)-1)/2;
			if(x1>=n) x1=n-1;
			res+=x1+1,tmp-=x1*(x1+1)/2;
		}
		if(res<minres) minres=res,x=i;
	}
	ans=s;
	for(int i=0;i<x;i++) ans+="0";
	k-=x*(n-1);
	while(k){
		ans+="1";
		int x1=((int)sqrt(8*k+1)-1)/2;
		if(x1>=n) x1=n-1;
		for(int i=0;i<x1;i++) ans+="0";
		k-=x1*(x1+1)/2;
	}
	cout<<ans<<"\n";
	return;
}
void Solve()
{
	
	return;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	int C,T=1;
	cin>>C>>T;
	while(T--){
		if(1<=C&&C<=3) Solve13();
		else if(4<=C&&C<=6) Solve46();
		else Solve();
	}
	return 0;
}
