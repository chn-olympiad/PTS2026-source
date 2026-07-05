#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T,n,k;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		string s;
		cin>>s;
		// s='+'+s;
		bool bl=0;
		for(int r=s.size();r<=15;r++){
			for(int i=0;i<(1<<r);i++){
				string t;
				for(int j=0;j<r;j++) if((i>>j)&1) t+='1';else t+='0';
				bool f=0;
				for(int j=0;j+s.size()-1<r;j++){
					if(t.substr(j,s.size())==s){
						f=1;
						break;
					}
				}
				if(!f) continue;
				int ans=0;
				for(int j=0;j<r;j++){
					for(int len=1;j+len-1<r;len++){
						if(t.substr(j,len)<s) ans++;
					}
				}
				if(ans==k){
					cout<<t<<"\n";
					bl=1;
					break;
				}
			}
			if(bl) break;
		}
		if(!bl) cout<<"Impossible\n";
	} 
	return 0;
}
