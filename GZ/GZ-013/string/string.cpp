#include<bits/stdc++.h>
using namespace std;
using ll=long long;
constexpr int N=205;
ll c,T,n,k2,ans;
bool flag2=0;
char a[N],b[N];
void dfs(ll k,ll n2){
	if(k==n2+1){
		ans=0;
		bool flag3=0;
		for(int i=1;i<=n2;i++){
			for(int j=1;j<=n2-i+1;j++){
				ll l=1;
				ll flag=0;
				for(int j2=j;j2<=j+i-1;j2++){
					if(b[j2]>a[l]){
						flag=1;
						break;
					}else if(b[j2]<a[l]){
						flag=-1;
						break;
					}
					l++;
					if(l>n) break;
				}
				if(flag==0&&n>i) flag=-1;
				if(flag==-1) ans++;
				if(flag==0&&n==i) flag3=1;
			}
		}
		if(ans==k2&&flag3){
			for(int i=1;i<=n2;i++){
				cout<<b[i];
			}
			cout<<'\n';
			flag2=1;
		}
		return;
	}
	if(flag2) return;
	for(int i='0';i<='1';i++){
		if(flag2) return;
		b[k]=char(i);
		dfs(k+1,n2);
		b[k]='\0';
	}
	return;
}
void solve(){
	cin>>n>>k2;
	flag2=0;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=n;i<=15;i++){
		dfs(1,i);
	}
	if(!flag2) cout<<"Impossible\n";
	return;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
