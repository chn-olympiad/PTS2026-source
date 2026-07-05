#include <bits/stdc++.h>
using namespace std;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
const int N=205;
int c,T;
int n,k;
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
//bool operator < (string s1,string s2){
//	if(s1.size()<s2.size()) return 1;
//	if(s1.size()>s2.size()) return 0;
//	for(int i=0;i<min(s1.size(),s2.size());i++)
//		if(s1[i]<s2[i]) return 1;
//		else if(s1[i]>s2[i]) return 0;
//	return 0;
//}

bool check(string a,string b){
	for(int i=0;i<b.size()-a.size()+1;i++)
		if(a==b.substr(i,a.size())) return 1;
	return 0;
}

namespace Subtast1{
	void solve(){
		cin>>n>>k;
		string s;cin>>s;
		for(int i=n;i<=15;i++){
			for(int j=0;j<(1<<i);j++){
				string now="#";
				
				int x=j,cnt=0;
				while(x){
					now.push_back(char(x%2+'0'));
					x>>=1,cnt++;
				}
				
				while(cnt<i){cnt++;now.push_back('0');}
				
				
				if(!check(s,now)) continue;
				
				
//				if(now=="#011100")cerr<<i<<':'<<now<<'\n';
				int sum=0;
				for(int k=1;k<=i;k++){
					for(int len=1;k+len-1<=i;len++){
						if(now.substr(k,len)<s)
							sum++;
//						cerr<<now.substr(k,len)<<' '<<s<<'\n';
					}
						
				}
				if(sum==k){
					now.erase(now.begin());
					cout<<now<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}

namespace Subtast2{
	void solve(){
		cin>>n>>k;
		string s;cin>>s;
		for(int i=max(n,k/(n-1));i<=k/(n-2);i++){
			for(int j=0;j<(1<<min(7,i));j++){
				string now="#";
				
				for(int k=1;k<=i-min(7,i);k++) now.push_back('0');
				
				int x=j,cnt=0;
				while(x){
					now.push_back(char(x%2+'0'));
					x>>=1,cnt++;
				}
				
				while(cnt<min(7,i)){cnt++;now.push_back('0');}
				
				if(!check(s,now)) continue;
				
				
				
				int sum=0;
				for(int k=1;k<=i;k++){
					for(int len=1;k+len-1<=i;len++){
						if(now.substr(k,len)<s)
							sum++;
//						cerr<<now.substr(k,len)<<' '<<s<<'\n';
					}
					
				}
				if(sum==k){
					now.erase(now.begin());
					cout<<now<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}

namespace Subtast3{
	void solve(){
		cin>>n>>k;
		string s;cin>>s;
		for(int i=max(n,k/(n-1));i<=k/(n-2);i++){
			for(int j=0;j<(1<<min(7,i));j++){
				string now="#";
				
				for(int k=1;k<=i-min(7,i);k++) now.push_back('0');
				
				int x=j,cnt=0;
				while(x){
					now.push_back(char(x%2+'0'));
					x>>=1,cnt++;
				}
				
				while(cnt<min(7,i)){cnt++;now.push_back('0');}
				
				if(!check(s,now)) continue;
				
				
				
				int sum=0;
				for(int k=1;k<=i;k++){
					for(int len=1;k+len-1<=i;len++){
						if(now.substr(k,len)<s)
							sum++;
//						cerr<<now.substr(k,len)<<' '<<s<<'\n';
					}
					
				}
				if(sum==k){
					now.erase(now.begin());
					cout<<now<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}
/*~~~~~~~~~~~~~~~~~~~~ Boundary Line ~~~~~~~~~~~~~~~~~~~~*/
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(c<=3){
		while(T--) Subtast1::solve();
	}else if(c<=6){
		while(T--) Subtast2::solve();
	}else{
		while(T--) Subtast3::solve();
	}
	return 0;
}