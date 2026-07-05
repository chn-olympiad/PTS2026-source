#include<bits/stdc++.h>
//#define int long long 
using namespace std;
const int mod=998244353;
const int maxn=510;
int c,t,n,k;
string s;
//bool check(string a,string b){
//	
//}
void work(){
	bool fl=1;
	cin>>n>>k;cin>>s;
	for (int q=1;q<=15;q++){
		int base=(1<<q);
		for (int i=0+base;i<(1<<q)+base;i++){
			int tt=i;
			string tmp;
			while (tt){
				tmp=char(tt%2+'0')+tmp;
				tt/=2;
			}
			tmp.erase(tmp.begin());
			if (tmp.find(s)==string::npos)continue;
			int len=tmp.size();
			int cnt=0;
			for (int p=1;p<=len;p++)
				for (int j=0;j+p-1<len;j++){
					string v=tmp.substr(j,p);
					if (v<s)cnt++;
				}
//			cout<<tmp<<' '<<cnt<<'\n';
			if (cnt==k){
				cout<<tmp<<'\n';fl=0;
				return ;
			}
		}
	}
	if (fl)cout<<"Impossible\n";
//	int res=n*(n+1)/2-1;
//	cout<<res<<' '<<k<<'\n';
//	if (res>k){
//		cout<<"Impossible\n";
//		return ;
//	}
//	cout<<"YES\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>c>>t;
	while (t--){
		work();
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
