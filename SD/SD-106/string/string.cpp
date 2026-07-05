#include<bits/stdc++.h> //
using namespace std;
const int N=10000;
int c,t;
string tmp,s;
int a[N],stk[N],tp,n,k;
inline bool check(){
	for(int i=1;i<=tp-n+1;i++){
		bool f=1;
		for(int j=i;j<=i+n-1;j++)
			if(a[j-i+1]!=stk[j]){
				f=0;break;
			}
		if(f) return true; 
	}
	return false;
}
int calc(){
	int res=0; 
	for(int i=1;i<=tp;i++){
		string k="";
		for(int j=i;j<=tp;j++){
			string tt;
			if(stk[j]==0) tt="0";
			else tt="1";
			k=k+tt;
			if(k<s) res++; 
		}
	}
	return res;
}
void print(){
	for(int i=1;i<=tp;i++)
		cout<<stk[i];
	cout<<'\n';
}
void solve(){
	if(c>=1&&c<=3){
		cin>>n>>k;
		cin>>s;
		int p=0;
		for(char c:s){
			p++;
			if(c=='0') a[p]=0;
			else a[p]=1; 
		}
		for(int i=0;i<(1<<15);i++){
			tp=0;
			int k=i;
			while(k){
				stk[++tp]=k%2;
				k/=2;
			}
			if(i==0) stk[tp=1]=0;
			if(tp<n) continue;
			reverse(stk+1,stk+1+tp);
			if(check()){
				if(calc()==k){
					print();
					return;
				}
			} 
			if(stk[tp]==0){
				reverse(stk+1,stk+1+tp);
				if(check()){
					if(calc()==k){
						print();
						return;
					}
				} 
			}
		}
		cout<<"Impossible\n";
	} 
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
 	cin>>c>>t;
	while(t--)solve();
	return 0;
}
