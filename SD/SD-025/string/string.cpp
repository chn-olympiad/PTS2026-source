#include<bits/stdc++.h>
using namespace std;
const int N=2010;
int n,k,C,T,dp[N],last[N];
string s,t,ans;
void check(){
	if(t.size()>ans.size())
		return ;
	bool flag=0;
	for(int i=0;i<(int)t.size();i++){
		string sub=t.substr(i,s.size());
		if(s==sub)
			flag=1;
	}
	if(!flag)
		return ;
	int cnt=0;
	for(int i=0;i<(int)t.size();i++)
		for(int j=i;j<(int)t.size();j++){
			string sub=t.substr(i,j-i+1);
			if(sub<s)
				cnt++;
		}
	if(cnt==k&&t.size()<ans.size())
		ans=t;
}
void dfs(int num){
	check();
	if(num==15)
		return ;
	t.push_back('0');
	dfs(num+1);
	t.pop_back();
	t.push_back('1');
	dfs(num+1);
	t.pop_back();
}
int calc(int len){
	if(len<n)
		return len*(len+1)/2;
	else
		return (n-1)*(len-n+1)+(n-1)*n/2;
}
void output(int k){
	int v=k-last[k];
	for(int i=1;i<=k;i++)
		if(calc(i)==v){
			for(int j=1;j<=i;j++)
				cout<<0;
			if(last[k]!=0)
				cout<<1;
			else
				cout<<'\n';
			break;
		}
	if(last[k])
		output(last[k]);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
		if(C<=3){
			t.clear();
			ans.clear();
			for(int i=1;i<=16;i++)
				ans.push_back('1');
			dfs(0);
			if(ans.size()>15)
				cout<<"Impossible"<<'\n';
			else
				cout<<ans<<'\n';
		}
		else if(C<=6){
			memset(dp,0x3f,sizeof dp);
			memset(last,0,sizeof last);
			for(int i=n;i<=k;i++)
				if(calc(i)<=k)
					dp[calc(i)]=i;
			for(int i=1;i<=k;i++)
				for(int j=1;;j++){
					if(calc(j)>i)
						break;
					if(dp[i-calc(j)]+j+1<dp[i]){
						dp[i]=dp[i-calc(j)]+j+1;
						last[i]=i-calc(j);
					}
				}
			if(dp[k]<1e9)
				output(k);
			else
				cout<<"Impossible"<<'\n';
		}
	}
	return 0;
}
