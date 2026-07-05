#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2e2+10;
int n,k,f;
char s[N],t[N];
string b="",ans="";
inline void dfs(int x){
	if(f)return;
	string a="";
	for(int i=1;i<=x-1;i++)a+=t[i];
	if(a.find(b)!=-1){
		int cnt=0;
		for(int l=1;l<=x-1;l++){
			for(int r=l;r<=x-1;r++){
				string tmp=a.substr(l-1,r-l+1);
				if(tmp<b)cnt++;
			}
		}
		if(cnt==k){
			if(ans==""||ans.size()>a.size())ans=a;
			f=1;
			return;
		}
	}
	if(x==16)return;
	t[x]='0';
	dfs(x+1);
	t[x]='1';
	dfs(x+1);
}
inline void solve(){
	cin>>n>>k;
	cin>>(s+1);
	b="";
	for(int i=1;i<=n;i++)b+=s[i];
	f=0;
	ans="";
	dfs(1);
	if(!f)cout<<"Impossible\n";
	else cout<<ans<<"\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id,T;cin>>id>>T;
	while(T--)solve();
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


0 1
1 1
1

0 1
4 20
1100
*/
