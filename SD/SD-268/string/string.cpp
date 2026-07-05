#include <bits/stdc++.h>
using namespace std;
int n,k;
string s;
bool check(string t){
	int len=t.size(); 
	bool flag=false;
	for (int i = 0;i+n-1 < len;i ++) if (s==t.substr(i,n)) flag=true;
	if (!flag) return false;
	int num=0;
	for (int i = 0;i < len;i ++){
		int j=0;
		while (j<n&&i+j<len&&s[j]==t[i+j]) ++j;
		if (j==n){
			num+=n-1;
			continue;	
		}
		if (s[j]<t[i+j]){
			num+=j;
			continue;	
		}
		num+=len-i;
	}
//	cout <<t<<' '<<num<<'\n';
	return num==k;
}
string ans;
bool isans;
void dfs(int i,int j,string k){
	if (isans) return;;
	if (i==j){
		if (check(k)){
			ans=k;
			isans=true;			
		}
		return;
	}
	dfs(i+1,j,k+"0");
	dfs(i+1,j,k+"1");
}
void solve3(){
	string dat=s;
	if (check(dat)){
		cout <<dat<<'\n';
		return;	
	}
	isans=false;
	for (int i = n;!isans&&i<=15;i++){
		dfs(0,i,"");
	}
	if (!isans){
		cout <<"Impossible\n";
		return;
	}
	cout <<ans<<'\n';
}

void solve4_6(){
	if (n==1){
		cout <<"Impossible\n";
		return;	
	}
	vector<int> sz(n+5,0);
	for (int i = 1;i <= n;i ++){
		sz[i]=i*(i+1)/2;	
	}
	if (sz[n]-1>k){
		cout <<"Impossible\n";
		return;	
	}
	int l=n,r=40000,mid;
	while (l<r){
		mid=(l+r+1)>>1;
		if ((2*mid-n+2)*(n-1)/2<=k) l=mid;
		else r=mid-1;	
	}
	int mn=1e8,id=0;
	for (int i = n;i <= l;i ++){
		long long lenn=i;
		int dat=k;
		dat-=(2*i-n+2)*(n-1)/2;
		for (int j = n-1;j > 0;j --){
			lenn+=dat/sz[j]*(j+1);
			dat%=sz[j];
		}
		if (lenn<mn){
			mn=lenn;
			id=i;
		}	
	}
//	cout <<mn<<' ';/
	for (int i = 1;i <= id;i ++) ans+="0";
	k-=(2*id-n+2)*(n-1)/2;
//	cout <<l<<' ';
//	cout <<(2*l-n+2)*(n-1)/2<<'\n';
//	cout <<k<<' ';
	for (int i = n-1;i > 0;i --){
//		cout <<sz[i]<<' '; 
//		cout <<k/sz[i]<<' ';
		int num=k/sz[i];
		k%=sz[i];
		while (num--){
			ans+="1";
			for (int j = 1;j <= i;j ++) ans+="0";	
		}
	}
	cout <<ans<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	freopen("string2.in","r",stdin);
//	freopen("2.ans","w",stdout);
	int C,T;
	cin >>C>>T;
	while (T--){
		cin >>n>>k>>s;
		ans="";
		isans=false;
		if (C<=3) solve3();
		else if (C<=6) solve4_6();
	}
	return 0;	
} 	
//000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001001010
//00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
