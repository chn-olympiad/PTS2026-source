#include<bits/stdc++.h>
using namespace std;
int n,k,fl,minn;
string s,mint;
bool comp(string t){
	for(int i=0;i<min(t.size(),s.size());i++){
		if(t[i]>s[i])return false;
		if(t[i]<s[i])return true;
	}
	if(t.size()<s.size())return true;
	else return false;
}
bool ch(string t){
	//if(t=="10")cout<<t<<" "<<t.find(s)<<endl; 
	if(t.find(s)==-1)return false;
	int ans=0;
	for(int i=0;i<t.size();i++){
		for(int j=i;j<t.size();j++){
			ans+=comp(t.substr(i,j-i+1));
		}
	}
	//if(t=="10")cout<<t<<" "<<ans<<" "<<comp("0")<<endl; 
	return (ans==k);
}
void dfs(int len,string s){
	if(len>15)return;
	if(ch(s)){
		fl=1;
		if(s.size()<minn){
			minn=s.size();
			mint=s;
		}
		return;
	}
	if(fl)return;
	dfs(len+1,s+"0");
	dfs(len+1,s+"1");
}
void mian(){
	cin>>n>>k>>s;
	minn=2e9;
	mint="Impossible";
	fl=0;
	dfs(1,"");
	cout<<mint<<"\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int testid,t;
	cin>>testid>>t;
	while(t--)mian();
	return 0;
}
