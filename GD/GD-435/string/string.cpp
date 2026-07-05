#include<bits/stdc++.h>
#define rep(i,j,k) for(int i=(j);i<=(k);++i)
#define dwn(i,j,k) for(int i=(j);i>=(k);--i)
using namespace std;
const int N=55;
int n,k,c,T;
string s;
void sol1(){
	rep(len,1,n)rep(st,0,(1<<len)-1){
		string t;
		vector<string>f;
		dwn(i,len-1,0)if((1<<i)&st)t.push_back('1');else t.push_back('0');
		rep(i,0,len-1)rep(j,i,len-1)f.emplace_back(t.substr(i,i-j+1)),cout<<t.substr(i,i-j+1)<<'\n';
		if(k>f.size())break;
		sort(f.begin(),f.end());
		if(f[k-1]<s&&(k==f.size()||f[k]>=s))return cout<<st<<'\n',void();
	}cout<<"Impossible\n";
}
void sol2(){}
void sol3(){}
void solve(){
	cin>>n>>k>>s;
	if(c<=3)sol1();
	else if(c<=6)sol2();
	else if(c<=9)sol3();
	else sol1();
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;
	while(T--)solve();
	return 0;
}