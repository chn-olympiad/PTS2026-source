//SN-1016  西安铁一中学 王圣凯 
#include<bits/stdc++.h>
using namespace std;
#define ll long long
int n,k;
string s;
bool chk(string t){
	int fl=0;
	for(int i=0;i+n-1<t.size();i++){
		if(t.substr(i,n)==s)fl=1;
	}
	if(fl==0)return false;
	int ret=0;
	for(int l=0;l<t.size();l++){
		for(int r=l;r<t.size();r++){
			if(t.substr(l,r-l+1)<s)ret++;
		}
	}
	return ret==k;
}
void sol(){
	cin>>n>>k>>s;
	for(int i=n;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			string t;
			for(int k=0;k<i;k++)
				if((1<<k)&j)t+='1';
				else t+='0';
			if(chk(t)){
				cout<<t<<'\n';
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);cin.tie(0);
	int c,t;cin>>c>>t;
	while(t--)sol();
	return 0;
}

