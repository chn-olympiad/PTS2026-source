#include<bits/stdc++.h>
using namespace std;
int n,k,ans;
string s;
bool check(string wk){
	if(wk.find(s)==string::npos)return false;
	int sum=0,m=wk.size();
	for(int i=0;i<m;i++){
		int j=i;
		string cnt="";
		for(int j=i;j<m;j++)
			cnt+=wk[j],sum+=(cnt<s);
	}
	return sum==k;
}
string bfs(){
	queue<string>q;
	q.push("0"),q.push("1");
	while(!q.empty()){
		string now=q.front();q.pop();
		if(now.size()>15)continue;
		if(now.size()>=n&&check(now))return now;
		q.push(now+"0"),q.push(now+"1");
	}
	return "Impossible";
}
string solve();
int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,t;cin>>id>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		int flag=0;
		for(int i=0;i<s.size();i++)
			if(s[i]=='1')flag=1;
		if(!flag&&n>=16){
			cout<<solve()<<"\n";
			continue;
		}
		cout<<bfs()<<"\n";
	}
	return 0;
}
string solve(){
	int sum=0;
	for(int i=2;i<=n;i++)sum+=i;
	if(sum>k)return "Impossible";
	int cnt=(k-sum)/(n-1);
	for(int i=1;i<=cnt;i++)s+='0';
	k-=sum+cnt*(n-1);
	for(int i=300;i>=1;i--){
		int sum=(i+1)*i/2;
		while(k>=sum){
			k-=sum,s+='1';
			for(int j=1;j<=i;j++)s+='0';
		}
	}
	return s;
}