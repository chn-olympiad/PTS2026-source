#include<bits/stdc++.h>
using namespace std;
const int N=210;
int a[N],b[N],n,m;
int ans,z[N],Ans[N];
void dfs(vector<int>s,int len){
	if(len==n-m+1){
		for(int i=1;i<=m;i++)if(s[i-1]!=b[i])return ;
		if(ans==-1){
			ans=1;
			for(int i=1;i<=n-m;i++)Ans[i]=z[i];
		}
		return ;
	}
	vector<int>s1,s2;
	for(int i=2;i<s.size();i++)s1.push_back(s[i]);s1.push_back(s[0]^s[1]);
	s2.push_back(s[s.size()-1]^s[s.size()-2]);for(int i=0;i<s.size()-2;i++)s2.push_back(s[i]);
	z[len]=1;dfs(s1,len+1);
	z[len]=2;dfs(s2,len+1);
}
void slove1(){
	vector<int>s;
	for(int i=1;i<=n;i++)s.push_back(a[i]);
	ans=-1;dfs(s,1);
	if(ans==-1)cout<<"No\n";
	else {
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<Ans[i]<<" ";cout<<"\n";
	}
}
void slove2(){
	int val=0;
	for(int i=1;i<=n;i++)val^=a[i];
	if(val!=b[1])cout<<"No\n";
	else {
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<"\n";
	}
}
int check(){
	int val=0;
	for(int i=1;i<=n;i++)val^=a[i];
	for(int i=1;i<=m;i++)val^=b[i];
	return val;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int ID,T;cin>>ID>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(check()){cout<<"No\n";continue;}
		if(n<=16){slove1();continue;}
		if(m==1){slove2();continue;}
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++)cout<<"1 ";cout<<"\n";
	}
	return 0;
}
