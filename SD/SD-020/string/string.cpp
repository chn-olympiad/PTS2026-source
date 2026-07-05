#include<bits/stdc++.h>
using namespace std;
namespace lkwbian{
	using ll=long long;
	int C,T;
	int n,k;
	void Main(){
//		freopen("string.in","r",stdin);
//		freopen("string.out","w",stdout);
		cin.tie(nullptr)->sync_with_stdio(0);
		cin>>C>>T;
		if(c>3){
			while(T--){
				
			}
		}
		while(T--){
			cin>>n>>k;
			string raw;
			cin>>raw;
			int s=0;
			for(int i=0;i<n;i++)
				s|=raw[i]<<n-i+1;
			for(int len=n;len<=15;len++){
				for(int x=0;x<(1<<len);++x){
					bool flg=0;
					int tot=0;
					for(int l=0,t;l<len;l++)
						for(int r=l;r<len;r++){
							t=(x>>l)&(1<<r-l+1)-1;
							flg|=(t==s);
							tot+=(t<s);
						}
					if(flg and tot==k){
						
					}
				}
			}
		}
	}
}
signed main(){
	lkwbian::Main();
	return 0;
}
// Win@2026SX_Day1#AK!
