#include<bits/stdc++.h>
#define ll long long

using namespace std;

const int N = 405,M = 6005;

int c,T;
int n,k;

namespace S1{
	char t[N],s[N];
	bool tt=0;
	void dfs(int i,int len) {
		if(tt)return ;
		if(i>len) {
			bool tmp=0;
			for(int i=1;i+n-1<=len;i++){
				bool flag=1;
				for(int j=i;j<=i+n-1;j++)
					if(t[j]!=s[j-i+1]){
						flag=0;
						break;
					}
				if(flag)tmp=1;
			}
			if(!tmp)return ;
			ll sum=0;
			for(int i=1;i<=len;i++){
				for(int j=i;j<=len;j++){
					if(t[j]<s[j-i+1]){
						sum+=len-i+1;
						break;
					}
					else if(t[j]>s[j-i+1]){
						sum+=j-i;
						break;
					} 
					if(j-i+1>=n){
						sum+=n-1;
						break;
					}
					if(j==len){
						sum+=len-j+1;
					}
				}
			}
			if(sum==k){
				for(int i=1;i<=len;i++)
					cout<<t[i];
				tt=1;
				cout<<"\n";
				return ;
			}
			return ;
		}
		t[i]='0';
		dfs(i+1,len);
		if(tt)return ;
		t[i]='1';
		dfs(i+1,len);
	}
	void solve() {
		while(T--){
			tt=0;
			cin>>n>>k;
			for(int i=1;i<=n;i++)
				cin>>s[i];
			
			for(int i=1;i<=15;i++)
				t[i]='#'; 
			for(int i=n;i<=15;i++){
				dfs(1,i);
				if(tt)break;
			}
			if(!tt)cout<<"Impossible\n";
		}
	}
}
namespace S2 {
	ll f[M],lst[M];
	char s[N];
	void solve() {
		while(T--) {
			cin>>n>>k;
			
			for(int i=1;i<=n;i++)
				cin>>s[i];
			for(int i=1;i<=k;i++)
				f[i]=1e9+7,lst[i]=0;
			f[0]=0;
			k-=n*(n-1)/2+n-1;
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;i++) 
				cout<<"0";
			
			for(int i=1;i<=k;i++){
				for(ll j=1;j<n && j*(j+1)/2<=i;j++) {
					if(f[i-j*(j+1)/2]+j+1<f[i]){
						f[i]=f[i-j*(j+1)/2]+j+1;
						lst[i]=i-j*(j+1)/2;
					}
				}
			}
			
			ll minn=1e9+7;
			for(int i=0;i<=k/(n-1);i++) 
				minn=min(minn,f[k-(n-1)*i]+i);
			
			for(int i=0;i<=k/(n-1);i++) {
				if(minn==f[k-(n-1)*i]+i) {
					for(int j=1;j<=i;j++)
						cout<<"0";
					int pos=k-(n-1)*i;
					while(pos){
						cout<<"1";
						for(int j=1;j<=f[pos]-f[lst[pos]]-1;j++)
							cout<<"0";
						pos=lst[pos];
					}
					break;
				}
			}
			cout<<"\n";
		}
	}
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	
	if(c<=3)S1::solve();
	else if(4<=c && c<=6)S2::solve();
	return 0;
}
