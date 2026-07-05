#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
int n,k;
string s,d;
int mn;
string ans;
void dfs(int dep){
	if(dep>15){
		return;
	}
//	cout<<d<<endl; 
	if(dep>=n){
		int flg=0;
		for(int i=0;i+n-1<dep;i++){
//			cout<<"//:"<<d.substr(i,n)<<'/'<<s<<endl;
			if(d.substr(i,n)==s){
				flg=1;
			}
		}
		if(flg){
			int cnt=0;
			string nw;
			for(int l=0;l<dep;l++){
				for(int r=1;r+l<=dep;r++){
					string nw=d.substr(l,r);
					cnt+=(nw<s);
				}
			}
			if(cnt==k){
				if(dep<mn){
					mn=dep;
					ans=d;
				}
			}
			else if(cnt>k){
				return;
			}
		}
	}
	string tp=d;
	d=tp+"0";
	dfs(dep+1);
	d=tp+"1";
	dfs(dep+1);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		s=s;
			mn=1e15;
			ans="";
			d="";
			dfs(0);
			if(mn>15){
				cout<<"Impossible\n";
			}
			else{
				cout<<ans<<endl;
			}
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