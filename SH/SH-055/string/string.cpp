#include<bits/stdc++.h>
using namespace std;
pair<int,int> dp[5005];
string to_str(int mo,int len){
	string now="";
	for(int i=len-1;i>=0;i--){
		if(mo&(1<<i))now+="1";
		else now+="0";
	}
	return now;
}
int check(string a,string b){
	bool flag=0;
	for(int i=0;i<b.length() && !flag;i++)flag|=(b.substr(i,a.length())==a);
	if(!flag)return -1;
	int ret=0;
	for(int i=0;i<b.length();i++){
		for(int j=i;j<b.length();j++){
			if(b.substr(i,j-i+1)<a)ret++;
		}
	}
	return ret;
}
void solve(int c){
	int n,k;
	cin>>n>>k;
	string s;
	cin>>s;
	if(c==1 || c==2 || c==3){
		int mo=-1;
		int len;
		for(len=s.length();len<=15;len++){
			for(int i=0;i<(1<<len);i++){
				if(check(s,to_str(i,len))==k){
					mo=i;
					break;
				}
			}
			if(mo!=-1)break;
		}
		if(mo!=-1)cout<<to_str(mo,len)<<'\n';
		else cout<<"Impossible\n";
	}
	if(c==4 || c==5 || c==6){
		if(k<n*(n+1)/2-1)cout<<"Impossible\n";
		else if(k==n*(n+1)/2-1)cout<<s<<'\n';
		else{
			k-=n*(n+1)/2-1;
			for(int i=1;i<=k;i++)dp[i].first=1,dp[i].second=k*2;
			for(int i=0;i<k;i++){
				for(int j=0;j<n;j++){
					int add;
					if(j==0)add=n-1;
					else add=j*(j+1)/2;
					if(dp[i+add].second>dp[i].second+j+1){
						dp[i+add].second=dp[i].second+j+1;
						dp[i+add].first=j;
					}
				}
			}
			string ret="";
			int cnt=0;
			while(k){
				cnt+=dp[k].first==0;
				if(dp[k].first!=0){
					for(int i=1;i<=dp[k].first;i++)ret+="0";
					ret+="1";
				}
				k-=dp[k].first==0?n-1:dp[k].first*(dp[k].first+1)/2;
			}
			for(int i=1;i<=cnt+n;i++)ret+="0";
			cout<<ret<<'\n';
			//cout<<check(s,ret)<<'\n';
		}
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		solve(c);
	}
}
