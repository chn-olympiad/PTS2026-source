#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5010;
const ll mod=998244353;
int c,T;
int n,k,a[30],ans[30],ch;
string s;
bool B;
void check(int x){
	int zs=0;
	for(int i=1;i<=x;i++){
		zs=0;
		for(int j=0;j<n;j++){
			if(a[i+j]==s[j]-'0'){
				zs++;
			}
		}
		if(zs==n) break;
	}
	if(zs!=n) return ;
	int w=0;
	for(int i=1;i<=x;i++){
		for(int j=1;j<=x;j++){
			if(i+j-1>x) break;
			bool fd=0,fc=0;
			for(int l=0;l<min(j,n);l++){
				if(a[i+l]!=s[l]-'0'){
					if(a[i+l]==0){
						fd=1;
					}
					else fc=1;
					break;
				}
			}
			if(fd||(j<n&&!fc)){
				w++;
			}
			if(w>k) break;
		}
		if(w>k) break;
	}
	if(w==k){
		if(x<ch){
			ch=x;
			for(int i=1;i<=x;i++) ans[i]=a[i];
		}
	}
}
void dfs(int x){
	if(x+1>=n) check(x-1);
	if(x>16){
		return ;
	}
	a[x]=0;
	dfs(x+1);
	a[x]=1;
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		B=0;
		for(int i=0;i<n;i++){
			if(s[i]=='1') B=1;
		}
		if(!B){
			if((n+2)*(n-1)/2>k||(n==1&&k>0)){
				cout<<"Impossible\n";
				continue;
			}
			int z=k,g=0;
			while(z>=n*(n-1)/2){
				if(z!=k) cout<<1;
				g=(2*z+n*n-3*n+2)/(n-1)/2;
				z=z-(2*g-n+2)*(n-1)/2;
				for(int i=1;i<=g;i++) cout<<0;
			}
			for(int i=n-2;i;i--){
				if(i*(i+1)/2>z) continue;
				g=z/(i*(i+1)/2);
				z=z-g*(i*(i+1)/2);
				for(int j=1;j<=g;j++){
					if(z!=k) cout<<1;
					for(int l=1;l<=i;l++) cout<<0;
				}
			}
			cout<<"\n";
		}
		else{
			ch=100;
			dfs(1);
			if(ch==100) cout<<"Impossible\n";
			else{
				for(int i=1;i<=ch;i++){
					cout<<ans[i];
				}
				cout<<"\n";
			}
		}
	}
	return 0;
}
