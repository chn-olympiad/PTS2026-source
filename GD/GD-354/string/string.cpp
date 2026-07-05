#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=3005;
int n,k;
string s;
bool chk(string t){
	int len=t.size();
	int fl=0,cnt=0;
	for(int l=0;l<len;l++){
		string q="";
		for(int r=l;r<len;r++){
			q+=t[r];
			if(q==s) fl=1;
			else if(q<s) cnt++; 
		}
	}
	if(cnt==k&&fl) return 1;
	return 0;
}
void sol(){
	cin>>n>>k;
	cin>>s;
	int fl=0;
	for(int len=s.size();len<=15;len++){
		for(int i=0;i<(1<<len);i++){
			string t;
			for(int j=0;j<len;j++){
				if(i&(1<<j))t+='1';
				else t+='0';
			}
			if(chk(t)){
				cout<<t<<'\n';
				fl=1;
				break;
			}
		}
		if(fl) break;
	}
	if(!fl){
		cout<<"Impossible\n";
	}
}
int dp[N];
string ans[N];
void init(int n,int k){
	for(int i=1;i<=k;i++){
		dp[i]=0;ans[i]="";
	}
	for(int i=1,c=1,nd=1;c<=k;nd++){
		dp[c]=nd+1;
		for(int j=1;j<dp[c];j++) ans[c]+='0';
		ans[c]+='1';
		if(i+1<n) c+=++i;
		else c+=i;
	}
	for(int i=2;i<=k;i++){
		if(dp[i]) continue;
		dp[i]=N;
		for(int j=1;j<i;j++){
			if(dp[j]+dp[i-j]<dp[i]){
				dp[i]=dp[j]+dp[i-j];
				ans[i]=ans[j]+ans[i-j];
			}
		}
	}
}
void sol1(){
	cin>>n>>k>>s;
	int q=n*(n+1)/2-1;
	if(k<q){
		cout<<"Impossible\n";
		return;
	}
	init(n,k);
	int mn=1e9;string S;
	int nd=n;
	while(q<=k){
		if(nd+dp[k-q]<mn){
			mn=nd+dp[k-q],S=ans[k-q]+s;
		}nd++;s+='0';q+=n-1;
	}
	cout<<S<<'\n';
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--){
		if(c==4||c==5||c==6) sol1();
		else sol();
	}
}
