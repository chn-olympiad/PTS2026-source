#include<bits/stdc++.h>
#define int long long
#define pb push_back
using namespace std;
string s;
int n,k;
bool num[114514];
string ans;
inline void check(int l){
	string t="";
	for(int i=0;i<l;i++){
		if(num[i]==0)t+="0";
		else t+="1"; 
	}
	bool flag=false;
	for(int i=0;i+n-1<l;i++){
		if(t.substr(i,n)==s)flag=true;
	}
	if(!flag)return;
	int cnt=0;
	for(int len=1;len<=l;len++){
		for(int i=0;i+len-1<l;i++){
			if(t.substr(i,len)<s)cnt++;
//			cout<<t.substr(i,len)<<endl;
		}
	}
	if(cnt==k){
		if(ans.size()>t.size())ans=t;
	}
}
void dfs(int i,int c){
	if(c==i){
		check(i);
		return;
	}
	num[c]=0;
	dfs(i,c+1);
	num[c]=1;
	dfs(i,c+1);
}
inline void solve1(){
	int t;
	cin>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		ans="0000000000000000";
		for(int i=n;i<=15;i++){
			dfs(i,0);
			if(ans!="0000000000000000")break;
		}
		if(ans=="0000000000000000")cout<<"Impossible"<<endl;
		else cout<<ans<<endl;
	} 
}
inline void solve2(){
	int t;
	cin>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(n==1){
			cout<<"Impossible"<<endl;
			continue;
		}
		vector<int> ans;
		int cnt=0;
		while(k){
			cnt++;
			k-=min(n-1,cnt);
			if(k<0){
				k+=min(n-1,cnt);
				cnt--;
				ans.pb(cnt);
				cnt=0;
			}
			if(k==0){
				ans.pb(cnt);
				break;
			}
			cout<<k<<endl;
		}
		for(int i=0;i+1<ans.size();i++){
			for(int j=1;j<=ans[i];j++)cout<<'0';
			cout<<'1';
		}
		if(ans.size())for(int j=1;j<=ans[ans.size()-1];j++)cout<<'0';	
		cout<<endl;
	}
}
main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c;
	cin>>c;
	if(c==1||c==2||c==3)solve1();
	if(c==4||c==5||c==6)solve2();
	if(c>=7)solve1();
	return 0;
}
