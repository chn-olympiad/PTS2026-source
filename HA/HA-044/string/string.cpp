#include <bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=-1;
const long long INF=0x3f3f3f3f,INFLL=0x3f3f3f3f3f3f3f3fll;
int C,T,n,k;
string s,s0;
bool chk(string s0){
	for(int i=0;i+s.length()<=s0.length();i++){
//		cout<<s0.substr(i,s.length())<<endl;
		if(s0.substr(i,s.length())==s) return true;
	}
	return false;
}
int check(string s0){
	int cnt=0;
	for(int i=0;i<s0.length();i++){
		for(int j=1;i+j<=s0.length();j++){
//			cout<<s0<<" "<<i<<" "<<j<<" "<<s0.substr(i,j)<<endl;
			if(s0.substr(i,j)<s) cnt++;
		}
	}
	return cnt;
}
bool solve(){
	for(int i=s.length();i<=15;i++){
		for(int sta=0;sta<(1<<i);sta++){
			s0.clear();
			for(int j=0;j<i;j++){
				s0.push_back(((sta>>j)&1)+'0'); 
			}
//			cout<<s0<<endl;
			if(chk(s0)&&check(s0)==k) return true;
		}
	}
	return false;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k>>s;
//		cout<<chk("0101")<<" "<<check("0101")<<endl;
		if(check(s)>k) cout<<"Impossible\n";
		else if(solve()) cout<<s0<<"\n";
		else cout<<"Impossible\n";
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
