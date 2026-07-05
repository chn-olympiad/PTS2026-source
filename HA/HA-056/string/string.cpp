#include<bits/stdc++.h>
using namespace std;
int c,t,n,k;
string s;
string p;
bool ck1,ck2;
void solve(){
	cin>>n>>k;
	cin>>s;
	for(int i=0;i<s.length();i++){
		if(s[i]=='0') ck2=1;
		if(s[i]=='1') ck1=1;
	}
	if(!ck1){
		cout<<"Impossible"<<endl;
		return;
	}
	if(!ck2){
		int i=1;
		while(i*(i+1)<2*k) i++;
		if(i<=s.length())
		{
		for(int j=1;j<=i;j++) cout<<1;	
		cout<<endl;	
		}
		else cout<<"Impossible"<<endl;
		return;
	}
	int i=1;
	while(i*(i+1)<2*k) i++;
	if(i>s.length()) cout<<"Impossible"<<endl;
	else{
		for(int j=1;j<=i;j++) cout<<s[j-1];
		cout<<endl;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--) solve();
	return 0;
}
