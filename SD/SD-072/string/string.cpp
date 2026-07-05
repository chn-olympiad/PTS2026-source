#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll N=2e5+20;
int mian(){
	ll n,k;
	string s;
	cin>>n>>k;
	cin>>s;
	if(n<=15){
		for(int oo=1;oo<=15;oo++){
			if((oo+1)*oo/2<=k) continue;
//			cout<<oo<<'\n';
			for(int o=0;o<(1<<oo);o++){
				vector<string> v;
				for(int i=1;i<=oo;i++){
					string nows="";
					for(int j=i;j<=oo;j++){
						if(o&(1<<(j-1))) nows+="1";
						else nows+="0";
						v.push_back(nows);
					}
				}
				sort(v.begin(),v.end());
				ll cnt=0;
				for(auto t:v){
					if(t<s) cnt++;
					else break;
				}
				if(k==cnt){
					for(int i=1;i<=oo;i++){
						if(o&(1<<(i-1))) cout<<"1";
						else cout<<"0";
					}
					cout<<'\n';
					return 0;
				}
			}
		}
		
		cout<<"Impossible\n";
		return 0;
	} 
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll c,t;
	cin>>c>>t;
	while(t--){
		mian();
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
