#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3fll
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
namespace cjr2010{
	int SUB;
	namespace SUB1{
		int n,k;
		char s[20],t[20];
		void MAIN(){
			cin>>n>>k;
			cin>>(s+1);
			For(m,n,15){
				For(S,0,(1<<m)-1){
					For(i,1,m) t[i]='0'+((S>>(i-1))&1);
					bool flag=0;
					int cnt=0;
					For(l,1,m){
						For(r,l,m){
							int lcp=0;
							while(lcp+1<=min(n,r-l+1)&&s[lcp+1]==t[l+lcp+1-1]) lcp++;
							if(lcp==n&&n==r-l+1){
								flag=1;
								continue;
							}
							if(lcp==r-l+1){
								cnt++;
								continue;
							}
							if(lcp<n&&t[l+lcp+1-1]<s[lcp+1]) cnt++;
						}
					}
					if(flag&&cnt==k){
						For(i,1,m) cout<<t[i];
						cout<<"\n";
						return ;
					}
				}
			}
			cout<<"Impossible\n";
		}
		void _MAIN(){}
	}
	namespace SUB2{
		const int N=2005;
		int n,k;
		char s[N];
		int f[N];
		int g(int x){
			int res=0;
			For(i,1,x) res+=min(x-i+1,n-1);
			return res;
		}
		void MAIN(){
			cin>>n>>k;
			cin>>(s+1);
			memset(f,0x3f,sizeof(f));
			For(i,n,114514){
				if(g(i)<=k) f[g(i)]=i;
			}
			For(i,0,k){
				if(f[i]==inf) continue;
				For(j,1,114514){
					if(i+g(j)<=k) f[i+g(j)]=min(f[i+g(j)],f[i]+1+j);
				}
			}
			if(f[k]==inf) cout<<"Impossible\n";
			else cout<<f[k]<<"\n";
		}
		void _MAIN(){}
	}
	void MAIN1(){
		if(SUB<=3){
			SUB1::MAIN();
			SUB1::_MAIN();
			return ;
		}
		if(SUB<=6){
			SUB2::MAIN();
			SUB2::_MAIN();
			return ;
		}
	}
	void _MAIN1(){}
	int T;
	void MAIN(){
		cin>>SUB>>T;
		For(_,1,T) MAIN1(),_MAIN1();
	}
}
signed main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);cjr2010::MAIN();
	return 0;
}