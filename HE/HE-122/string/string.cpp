#include<bits/stdc++.h>
#define int long long

using namespace std;
int c,T;
string s;
int n,k;
string ans;
bool dc[30010], pl[30010];
inline void init(){
	int u=0;
	for(int i=1;i<=210;i++){
		u+=i;
		cout<<i<<' '<<u<<'\n';
		dc[u]=i; 
		pl[i]=u;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	init();
	while(T--){
		cin>>n>>k>>s;
		bool f1=0,f2=0;
		s=' '+s;
		for(int i=1;i<=n;i++){
			if(s[i]!='0'){
				f1=1;
			}if(s[i]!='1'){
				f2=1;
			}
		}
		cout<<s<<'\n';
	}
	return 0;
} 
/*
²»»áqwq 
*/
