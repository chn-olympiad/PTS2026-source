#include<bits/stdc++.h>
#define int long long
using namespace std;const int N=1002;
int n,k,s[N];
namespace Sub1{
	string S,T;int t[N];
	inline void solve(){
		S="";
		for(int i=1;i<=n;i++)S+=(s[i]+'0');
		for(int m=n;m<=15;m++){
			for(int R=0;R<(1<<m);R++){
				for(int i=0;i<m;i++)t[i]=((R>>i)&1);
				bool flag=0;int cnt=0;
				for(int i=0;i<m;i++){
					T="";
					for(int j=i;j<m;j++){
						T+=(t[j]+'0'),flag|=(S==T),cnt+=(T<S);
					}
				}
				if(flag&&cnt==k){
					for(int i=0;i<m;i++)cout<<t[i];
					cout<<"\n";return;
				}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace Sub2{
	int now;
	inline void solve(){
		now=n,k-=(now*(now+1)/2-1);
		if(k<0){cout<<"Impossible\n";return;}
		while(k){
			if(k>=min(now,n-1))k-=min(now,n-1),now++;
			else{
				while(now--)cout<<"0";
				cout<<"1",now=1,k--;
			}
		}
		while(now--)cout<<"0";
		cout<<"\n";
	}
}
namespace Sub3{
	inline void solve(){
		
	}
}
signed main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int _C,_T;cin>>_C>>_T;
	while(_T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){char ch;cin>>ch,s[i]=(ch-'0');}
		if(1<=_C&&_C<=3){
			Sub1::solve();
		}
		else if(4<=_C&&_C<=6){
			Sub2::solve();
		}
		else if(7<=_C&&_C<=9){
			Sub3::solve();
		}
	}
	return 0;
}