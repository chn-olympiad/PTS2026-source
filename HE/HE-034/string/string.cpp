#include<bits/stdc++.h>
using namespace std;
#define ll long long 
#define mod 998244353
int dp[114514];

void dfs(int x,string s,string ans){
	 
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	for(int i=1;i<=1145;i++){
		dp[i]=(1+i)*i/2;
	}
	int c,t;
	cin>>c>>t;
	while(t--){
		string s;
		int n,k;
		cin>>n>>k;
		cin>>s;
		string ans=s;
		if(c<=6){
			if(s=="0"&&k>0){
				cout<<"Impossible"<<endl;
				continue;
			}
			if(s=="0"){
				cout<<"0"<<endl;
				continue;
			}
			if(k<=(s.size()+1)*(s.size())/2-1){
				cout<<"Impossible"<<endl;
			}else{
				k-=(s.size()+1)*(s.size())/2-1;
				while(k>=s.size()-1){
					ans=ans+"0";
					k-=(s.size()-1);
				}
				int r=s.size()-1;
				cout<<"!!!"<<k<<endl;
				while(r>0){
					while(k>=dp[r]){
						ans=ans+"1";
						for(int i=1;i<=r;i++){
							ans=ans+"0";
						}
						k-=dp[r];
					}
					r--;
				}
				if(k>0){
					cout<<"FU!";
				}
				cout<<ans<<endl;
			}
		}
	}
	return 0;
} 
