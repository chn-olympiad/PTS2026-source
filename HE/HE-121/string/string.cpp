#include<bits/stdc++.h>
#define int long long
using namespace std;

int c;
int t;
int n,k;
string s;

map<string,bool> vis;

inline bool check(string str){
	int cnt=0;
	bool flag=false;
	for(int i=0;i<str.size();i++){
		string tot="";
		for(int j=i;j<str.size();j++){
			tot+=str[j];
			if(tot<s)cnt++;
			else if(tot>s)break;
			else flag=true;
		}
	}
//	if(str=="101")cout<<cnt<<endl;
	if(cnt==k&&flag)return true;
	return false;
} 

string ans;

inline void dfs(string str){
	vis[str]=true;
	
	if(check(str)){
		if(ans.size()>str.size())ans=str;
		return ;
	}
	
	if(str.size()>15)return ;
	
	string t1="0"+str,t2="1"+str,t3=str+"0",t4=str+"1";
	
	if(!vis[t1])dfs(t1);
	if(!vis[t2])dfs(t2);
	if(!vis[t3])dfs(t3);
	if(!vis[t4])dfs(t4);
}

inline void solve() {
	cin>>n>>k;
	cin>>s;
	ans="1231323132132132132321321";
	vis.clear();
//	if(c<=3) {
		dfs(s);
		if(ans=="1231323132132132132321321")ans="Impossible";
		cout<<ans<<endl;
//	}
}
signed main() {

	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	cin.tie();
	cout.tie();
	
	cin>>c>>t;

	while(t--)solve();

	return 0;
}
/*
666被逼着来的，打省选居然是为了积累经验 luogu:1317007 
*/
