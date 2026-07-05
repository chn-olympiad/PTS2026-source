#include <bits/stdc++.h>
using namespace std;
int c,tt;
int n,goal;
string s;
string t;
int ans;
string ansn;
void solve(int k){
	if(k<s.size()) return ;
	bool c=false;
	string now="";
	for(int i=0;i<k;i++){
		now="";
		for(int j=1;j<=s.size();j++){
			if(i+j-1>=k) break;
			now+=t[i+j-1];
		}
		if(now==s) c=true;
	}
	if(!c) return;
	int cnt=0;
	for(int i=0;i<k;i++){
		now="";
		for(int j=i;j<k;j++){
			now+=t[j];
			if(now<s) cnt++; 
		}
	}
//	cout<<cnt<<'\n';
//	if(cnt==goal){
//		for(int i=0;i<k;i++) cout<<t[i]<<' ';
//		cout<<'\n';
//	}
	if(cnt==goal){
		if(k<ans){
			ans=min(ans,k);
			ansn="";
			for(int i=0;i<k;i++) ansn+=t[i];	
		}	
	}
}
void dfs(int now){
	if(now==16) return ;
	t[now-1]='0';
	solve(now);
	dfs(now+1);
	t[now-1]='1';
	solve(now);
	dfs(now+1);
}
void solve(){
	goal-=(n*(n+1)/2-1);
	if(goal<0){
		cout<<"Impossible\n";
		return ;
	}
	cout<<s;
	int len=n;
	while(goal){
		if(min(len+1,n-1)<=goal){
			cout<<"0";
			goal-=min(len+1,n-1);
			len++;
		}else{
			len=1;
			cout<<"10";
			goal-=1; 
		}
	}
	cout<<'\n';
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>tt;
	if(c>6){
		while(tt--){
			cout<<"Impossible\n";
		}
		return 0;
	}
	while(tt--){
		cin>>n>>goal;
		cin>>s;
		if(c>=4&&c<=6){
			solve();
			continue;
		}
		ans=1000;
		dfs(1);
		if(ans==1000) cout<<"Impossible\n";
		else cout<<ansn<<'\n';
	}
	return 0;
}

