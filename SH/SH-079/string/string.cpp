#include<bits/stdc++.h>
using namespace std;
int C,n,k,a[2005];
string s;
string sub(string t,int l,int r){
	string tt;
	for(int i=l;i<=r;i++){
		tt+=t[i];
	}
	return tt;
}
void solve(){
	cin>>n>>k;
	cin>>s;
	if(C<=3){
		for(int m=n;m<=15;m++){
			int mx=(1<<m)-1;
			for(int i=0;i<=mx;i++){
				string t;
				int tmp=i;
				for(int j=1;j<=m;j++){
					t+=(char)(tmp%2+'0');
					tmp>>=1;
				}
				int flag=0;
				for(int j=0;j+n-1<m;j++){
					if(s==sub(t,j,j+n-1))flag=1;
				}
				if(!flag)continue;
				int ct=0;
				for(int l=0;l<m;l++){
					for(int r=l;r<m;r++){
						if(sub(t,l,r)<s)ct++;
					}
				}
				if(ct==k){
					cout<<t<<'\n';
					return;
				}
			}
		}
		cout<<"Impossible\n";
	}
	else if(C<=6){
		if(n==1||k<n*(n+1)/2-1){
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<n;i++){
			a[i]=i*(i+1)/2;
		}
		int ct=n-1;
		while(a[ct]<k){
			a[ct+1]=a[ct]+n-1;
			ct++;
		}
		int flag=0;
		for(int i=ct;i>=1;i--){
			if(a[i]<=k){
				if(flag)cout<<1;
				for(int j=1;j<=i;j++)cout<<0;
				flag=1;
				k-=a[i];
			}
		}
		if(k)cout<<"10";
		cout<<'\n';
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;cin>>C>>T;
	while(T--)solve();
}
