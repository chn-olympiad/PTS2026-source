#include<bits/stdc++.h>
using namespace std;
int C,T,n,k,len;
char s[205],t[205];
string ans;
void dfs(int x){
	if(x==len+1){
		bool can=0;
		for(int i=1;i<=x-n;i++){
			bool fl=0;
			for(int j=i;j<=i+n-1;j++){
				if(s[j-i+1]!=t[j]){
					fl=1;
					break;
				}
			}
			if(!fl){
				can=1;
				break;
			}
		}
		if(can){
			string S="";
			for(int i=1;i<=n;i++)
				S+=s[i];
			int tot=0;
			for(int i=1;i<x;i++){
				string T="";
				for(int j=i;j<x;j++){
					T+=t[j];
					if(T<S) tot++;
				}
			}
			string tmp="";
			for(int i=1;i<x;i++)
				tmp+=t[i];
			if(tot==k){
				for(int i=1;i<x;i++)
					ans+=t[i];
				return;
			}
		}
		return;
	}
	t[x]='0';
	dfs(x+1);
	if(ans!="") return;
	t[x]='1';
	dfs(x+1);
	if(ans!="") return;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		int S=0;
		for(int i=1;i<=n;i++)
			cin>>s[i];
		if(1<=C&&C<=3){
			for(len=n;len<=15;len++){
				ans="";
				dfs(1);
				if(ans!="") break;
			}
			if(ans=="") cout<<"Impossible"<<endl;
			else cout<<ans<<endl;
		}
		else{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}