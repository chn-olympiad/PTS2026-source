#include<bits/stdc++.h>
using namespace std;
string s,ans;
int c,t,n,k;
bool isbig(string s1,string s2){
	for(int i=0;i<min(s1.size(),s2.size());i++){
		if(s1[i]!=s2[i]) return s1[i]>s2[i];
	}return s1.size()>s2.size();
}
bool check(string ss){
	bool match=0;
	for(int i=0;i<ss.size();i++){
		string sss="";
		for(int j=i;j<min(i+s.size(),ss.size());j++){
			sss.push_back(ss[j]);
		}
		if(sss==s) match=1;
	}
	if(!match) return 0;
	int cnt=0;
	for(int l=0;l<ss.size();l++){
		for(int r=l;r<ss.size();r++){
			string sss="";
			for(int i=l;i<=r;i++) sss.push_back(ss[i]);
			cnt+=(s>sss);
		}
	}
	return cnt==k;
}
void dfs(string now){
	if(now.size()>15) return;
	if(check(now)){
		if(ans=="Impossible") ans=now;
		else if(ans.size()>now.size()) ans=now;
		return;
	} 
	dfs(now+'0');
	dfs(now+'1');
}
void solve(){
	cin>>n>>k>>s;
	ans="Impossible";
	dfs("");
	cout<<ans<<"\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
