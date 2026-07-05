#include<bits/stdc++.h>
using namespace std;
string ans;
string s;
int n,k;
void check(string st);
void dfs(int step,string st);
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		ans="11111111111111111111111";
		cin>>n>>k;
		cin>>s;
//		if(n>15){
//			for(int i=0;i<=2000;i++) f[i]=1e9;
//			if(s[0]=='0'){
//				for(int i=0;i<=k;i++){
//					for(int j=0;j<=k;j++){
//						if(!nd[j]) continue;
//						if(f[i-j]+nd[j]<f[i])
//					}
//				}
//			}
//		}
//		cout<<s<<"\n";v
		dfs(0,"");
		if(ans.size()>15) cout<<"Impossible\n";
		else cout<<ans<<"\n";
	}
	return 0;
}
//0 5
//1 1
//1
//1 1
//0
//3 9
//101
//4 17
//1100
//4 20
//1100

void dfs(int step,string st){
	if(step==16||st.size()>ans.size()) return;
	if(st.size()>=s.size()) check(st);
	dfs(step+1,st+"0");
	dfs(step+1,st+"1");
}
void check(string st){
//	cout<<st<<"\n";
	int cnt=0,flg=0;
	for(int i=0;i<st.size();i++){
		string ss="";
		for(int j=i;j<st.size();j++){
			ss+=st[j];
			if(ss<s) ++cnt;
			if(ss==s) flg=1;
		}
	}
//	cout<<st<<"\n";
	if(cnt==k&&flg){
		if(st.size()<ans.size()){
			ans=st;
//			cout<<cnt<<"   "<<st<<"\n";
		}
	}
}
//0 5
//1 1
//1
//1 1
//0
//3 9
//101
//4 17
//1100
//4 20
//1100

