#include<bits/stdc++.h>
using namespace std;
int id,T;
string s,now,ans;
int n,k;
int check(){
	int ret=0;
	for(int i=0;i<now.length();i++){
		for(int j=i;j<now.length()&&j-i<s.length();j++){
			if(s[j-i]<now[j]) break;
			if(now[j]<s[j-i]){
				ret+=now.length()-j;
				break;
			}
			if(j-i+1!=s.length()) ret++;
		}
	}
	int flag=0;
	for(int i=0;i<now.length()&&now.length()-i>=s.length();i++){
		int Now=1;
		for(int j=i;j<now.length()&&j-i<s.length();j++){
			Now&=(now[j]==s[j-i]);
			if(!Now) break;
		}
		flag|=Now;
	}	
	return flag?ret:-1;
}
int len;
void dfs(int pos){
	if(check()==k){
		if(pos-1<len) ans=now,len=pos-1;
		return;
	}
	if(check()>k) return;
	if(pos==16) return;
	now.push_back('0');
	dfs(pos+1);
	now.pop_back();
	now.push_back('1');
	dfs(pos+1);
	now.pop_back();
}
pair<int,int> dp[2][2010][50][2];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>id>>T;
	if(id<=3){
		while(T--){
			cin>>n>>k;
			cin>>s;
			len=1e9;
			dfs(1);
			if(len!=1e9) cout<<ans<<'\n';
			else cout<<"Impossible\n";
		}
		return 0;
	}
}
