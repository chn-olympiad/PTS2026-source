#include<bits/stdc++.h>
#define ll long long
using namespace std;
int op,T,n,k;
string s,ans;
inline bool get(string t){
	bool flag=0;int cnt=0;
	for(int i=0;i<t.size();i++){
		string now="";
		for(int j=i;j<t.size();j++){
			now+=t[j];
			if(now==s) flag=1;
			if(now<s) cnt++;
		}
	}
	return cnt==k&&flag;
}
inline bool dfs(int len,string s){
	if(len==16) return 0;
	if(get(s)){ans=s;return 1;}
	if(!dfs(len+1,s+"0")) return dfs(len+1,s+"1");
	return 1;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>op>>T;
	while(T--){
		cin>>n>>k>>s;
		if(dfs(1,"")) cout<<ans<<endl;
		else cout<<"Impossible"<<endl;
	}
	return 0;
}
