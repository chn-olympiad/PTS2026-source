#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
string ans;
int mx,deep;
int n,k;
string s;
bool check(string a,string b){
	if(a=="")return 0;
	if(a==b)return 0;
	return a<b;
}
bool checkx(string a,string b){
	int nw=a.size();
	int cnt=0;
	for(int i=0;i<nw;i++){
		string zi="";
		for(int j=i;j<nw;j++){
			zi+=a[j];
			if(check(zi,b))cnt++;
			if(cnt>k)return 0;
		}
		if(cnt+(nw-i+1)*(nw-i+2)/2<k)return 0;
	}
	return cnt==k;
}
bool is(string a,string b){
	int n=a.size(),m=b.size();
	for(int i=0;i+m-1<n;i++){
		int j=i+m-1;
		string tmp="";
		for(int z=i;z<=j;z++)tmp+=a[z];
		if(tmp==b)return 1;
	}
	return 0;
}
void dfs(int now,string sum){
	if(now>deep)return;
	if(checkx(sum,s)&&is(sum,s)){
		if(now<mx){
			mx=now,ans=sum;
			return;
		}
	}
	dfs(now+1,sum+"0");
	dfs(now+1,sum+"1");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		ans="",mx=2e9;
		cin>>n>>k>>s;
		deep=15;
		dfs(0,"");
		if(mx!=2e9)cout<<ans<<"\n";
		else cout<<"Impossible\n";
	}
	return 0;
}
