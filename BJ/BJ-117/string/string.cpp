#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
using namespace std;
typedef long long ll;
#define cin slkdfjs
#define cout lksjfds
ifstream cin("string.in");
ofstream cout("string.out");
int TC,n,k;
string s;
namespace Baoli1{
	void Do(){
		int ln=16,ans=0;
		rep(st,0,(1<<15)-1){
			int nm=0;
			bool zc=false;
			rep(i,1,ln){
				string wt;
				for(int j=i;j>=1;--j){
					wt+=char(((st>>(j-1))&1)+'0');
					string cmp=wt;
					reverse(cmp.begin(),cmp.end());
					if(cmp==s){
						zc=true;
					}
					nm+=(cmp<s);
					if(nm>k){
						break;
					}
				}
				if(nm>k){
					break;
				}
				if(nm==k&&zc){
					if(i<ln){
						ln=i;
						ans=st;
					}
					break;
				}
			}
		}
		if(ln<=15){
			rep(i,0,ln-1){
				cout<<((ans>>i)&1);
			}
			cout<<"\n";
			return;
		}
		cout<<"Impossible\n";
	}
}
namespace Baoli2{
	void Do(){
		int nm=(n+2)*(n-1)/2;
		// cout<<nm<<"\n";
		if(nm>k){
			cout<<"Impossible\n";
			return;
		}
		string ans=s;
		int gs=n-1;
		bool fr=false;
		while(nm<k){
			if(nm+min(n-1,gs+1)<=k){
				gs=min(n-1,gs+1);
				nm+=gs;
				ans+="0";
			}else{
				if(!fr){
					nm-=gs;
					ans[int(ans.size())-1]='1';
					gs=0;
					fr=true;
					continue;
				}
				gs=0;
				ans+="1";
			}
		}
		string ans2=s;
		nm=(n+2)*(n-1)/2,gs=n-1;
		while(nm<k){
			if(nm+min(n-1,gs+1)<=k){
				gs=min(n-1,gs+1);
				nm+=gs;
				ans2+="0";
			}else{
				gs=0;
				ans2+="1";
			}
		}
		if(ans2.size()<ans.size()){
			ans=ans2;
		}
		cout<<ans<<"\n";
	}
}
void Do(int tt){
	cin>>n>>k;
	cin>>s;
	if(TC<=3){
		Baoli1::Do();
	}else if(TC<=6){
		Baoli2::Do();
	}
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>TC>>T;
	rep(i,1,T){
		Do(i);
	}
	return 0;
}