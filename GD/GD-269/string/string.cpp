#include<bits/stdc++.h>
using namespace std;

bool Med;
int id,t,n,num;
long long sum;
string s;
bool Mde;
inline int val(int m,int S){
	int res=0;
	bool op;
	for(int i=0;i<m;++i){
		if(i+n-1==m) return false;
		op=true;
		for(int j=0;j<n;++j){
			if(((S>>(i+j))&1)!=s[j]-'0'){
				op=false;
				break;
			}
		}
		if(op) break;
	}
	for(int i=0;i<m;++i){
		op=true;
		for(int j=0;j<n-1;++j){
			if(i+j==m) break;
			if(((S>>(i+j))&1)==s[j]-'0') ++res;
			else{
				if(((S>>(i+j))&1)==0) res+=m-(i+j);
				op=false;
				break;
			}
		}
		if(op&&i+n-1<m&&((S>>(i+n-1))&1)==0&&s[n-1]=='1') res+=m-(i+n-1);
	}
	return res;
} 
inline void work(){
	for(int len=n,mx;len<=15;++len){
		mx=1<<len;
		for(int j=0;j<mx;++j){
			if(val(len,j)==num){
				for(int i=0;i<len;++i) cout<<((j>>i)&1);
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
inline void solve(){
	cin>>n>>num>>s;
	if(n==1&&s[0]=='0'){
		cout<<"Impossible\n";
		return;
	}
	if(1<=id&&id<=3){
		work();
		return;
	}
	bool op=true;
	for(int i=0;i<n;++i) op&=(s[i]=='0');
	if(op){
		for(int len=n,tmp;;++len){
			tmp=min(len,n-1);
			sum=(len+1)*(n-1ll)-(tmp+1ll)*tmp/2;
			if(sum>num){
				cout<<"Impossible\n";
				return;
			}
			if(sum==num){
				for(int i=1;i<=len;++i) cout<<"0";
				cout<<'\n';
				return;
			}
		}
	}
	op=true;
	for(int i=0;i<n;++i) op&=(s[i]=='1');
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>id>>t;
	while(t--) solve();
	return 0;
}
/*
1 5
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
