#include<bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;
const int N=5e3+10;
const int MOD=998244353;
int n,k,m;
char s[N],t[N];
bool cmp(int l,int r){
	for(int i=1;i<=min(r-l+1,n);i++){
		if(t[l+i-1]<s[i]) return 1;
		else if(t[+i-1]>s[i]) return 0;
	}
	if(r-l+1==n) return 0;
	if(r-l+1<n) return 1;
	if(r-l+1>n) return 0;
}
bool dfs(int x,int lim){
	if(x==lim+1){
		int cnt=0;
		bool fl=0;
		for(int i=1;i+n-1<=lim;i++){
			bool f=1;
			for(int j=1;j<=n;j++){
				if(s[j]!=t[i+j-1]){
					f=0;
					break;
				}
			}
			if(f==1) fl=1;
		}
		if(!fl) return 0;
		for(int l=1;l<=lim;l++)
			for(int r=l;r<=lim;r++)
				if(cmp(l,r)) cnt++;
		if(cnt==k) return 1;
		return 0;
	}
	t[x]='0';
	if(dfs(x+1,lim)) return 1;
	t[x]='1';
	if(dfs(x+1,lim)) return 1;
	return 0;
}
void solve(int c){
	if(1<=c&&c<=3){
		cin>>n>>k;
		for(int i=1;i<=n;i++) cin>>s[i];
		for(int i=n;i<=15;i++){
			if(dfs(1,i)){
				cout<<"ans:";
				for(int j=1;j<=i;j++)
					cout<<t[j];
				cout<<endl;
				return;
			}
		}
		cout<<"Impossible"<<endl;
		return;
	} 
	cout<<"Impossible"<<endl;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;cin>>c>>T;
	while(T--) solve(c);
	return 0;
} 
