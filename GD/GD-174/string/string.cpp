#include<bits/stdc++.h>
using namespace std;
const int N = 15;
int c,T,n,k;

void next(string &s){
	int len = s.size();
	s[len-1] = (char)((int)(s[len-1])+1);
	for(int i=len-1;i>0;i--)
		if(s[i]=='2') s[i]='0',s[i-1]++;
}
bool check(string s,string t){
	if(t.find(s)==t.npos) return false;
	int len = t.size();
	int cnt = 0;
	for(int l=1;l<=len;l++)
		for(int i=0;i+l-1<len;i++)
			if(t.substr(i,l)<s) cnt++;
	if(cnt!=k) return false;
	return true;
}
void solve(){
	cin>>n>>k;
	string s,t;
	cin>>s;
	bool b = false;
	for(int i=n;i<=15;i++){
		t = "";
		for(int j=1;j<=i;j++) t+='0';
		while(t[0]!='2'){
			b = check(s,t);
			if(b) break;
			next(t);
		}
		if(b) break;
	}
	if(b) cout<<t<<"\n";
	else cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
