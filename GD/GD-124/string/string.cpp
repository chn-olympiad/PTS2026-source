/*
s[i] = 1,t[j] = 0
¹±Ï× L - j + 1 ¸ö 
15 
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N = 5000 + 5,mod = 998244353;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		int cnt1 = 0;
		for(int i=0;i<s.size();i++){
			cnt1 += s[i] == '1';
		}
		string res;
		for(int len = n;len <= 15 && res.empty();len++){
			for(int i=0;i<(1 << len);i++){
//				cerr<<i<<"!!!\n";
				string t;
				for(int j=0;j<len;j++){
					t.push_back(bool(i & (1 << j)) ? '1' : '0');
				}
				bool flag = false;
				for(int j=0;j + n - 1 < len;j++){
					if(t.substr(j,n) == s){
						flag = true;
						break;
					}
				}
				if(!flag) continue;
				int sum = 0;
				for(int j=0;j<len && sum <= k;j++){
					if(t[j] == '0' && cnt1){
						sum += len - j;
					}else{
						for(int l=1;j + l - 1 < len;l++){
							sum += t.substr(j,l) < s;
						}
					}
				}
//				cerr<<"OKK\n";
				if(sum == k){
					res = t;
					break;
				}
				
			}
//			cerr<<len<<" "<<"OK\n";
		}
		if(!res.empty()){
			cout<<res<<'\n';
		}else{
			cout<<"Impossible\n";
		}
		
	}
	return 0;
}
/*

*/
