#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=2;
unsigned long long fast_pow (unsigned long long a,unsigned long long b) {
	if(b<=0ull) {
		return 1ull;
	}
	unsigned long long tmp=fast_pow(a,b/2);
	if(b%2) {
		return (tmp*tmp)*a;
	}
	else {
		return tmp*tmp;
	}
}
int c,t;
int n,m;
int a[255],b[255];
int ans[255],anss;
int ddd[1005],x;
int sum;
bool flag;
unsigned long long s,tmp,cnt,cntt;
bool dfs (int l,int r,unsigned long long tmpp,int step2) {
	cout<<tmpp<<" "<<step2<<"\n";
	//cout<<l<<" "<<r<<endl;
	if(r-l+1==m) {
		if(cnt*fast_pow(mod,step2)==tmpp) {
			return true;
		}
		else {
			return false;
		}
	}
	x=ddd[r+1];
	ddd[r+1]=ddd[l]^ddd[l+1];
	if(dfs(l+2,r+1,tmpp-ddd[l]*fast_pow(mod,step2)-ddd[l+1]*fast_pow(mod,step2+1)+ddd[r+1]*fast_pow(mod,r-l+1+step2),step2+2)) {
		ans[n+l-r]=1;
		return true;
	}
	ddd[r+1]=x;
	x=ddd[l-1];
	ddd[l-1]=ddd[r]^ddd[r-1];
	if(dfs(l-1,r-2,(tmpp-ddd[r]*fast_pow(mod,step2+r-l)-ddd[r-1]*fast_pow(mod,step2+r-l-1))*mod+ddd[l-1],step2)) {
		ans[n+l-r]=2;
		return true;
	}
	x=ddd[l-1];
	return false;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	if(c==3) {
		while(t--) {
			cin>>n>>m;
			tmp=1;
			cnt=0;
			for(int i=1;i<=n;i++) {
				cin>>a[i];
			}
			for(int i=1;i<=m;i++) {
				cin>>b[i];
			}
			cnt=a[1];
			for(int i=2;i<=n;i++) {
				cnt^=a[i];
			}
			if(cnt==b[m]*1ull) {
				cout<<"Yes\n";
				for(int i=1;i<n;i++) {
					cout<<"1 ";
				}
				cout<<"\n";
			}
			else {
				cout<<"No\n";
			}
		}
	}
	else {
		while(t--) {
			cin>>n>>m;
			tmp=1;
			cntt=0;
			for(int i=1;i<=n;i++) {
				cin>>a[i];
				cntt+=a[i]*tmp;
				tmp*=mod;
				ddd[n+i]=a[i];
			}
			tmp=1;
			cnt=0;
			for(int i=1;i<=m;i++) {
				cin>>b[i];
				cnt+=b[i]*tmp;
				tmp*=mod;
			}
			//cout<<cntt<<" "<<cnt<<"\n";
			if(n>m) {
				if(dfs(n+1,n*2,cntt,0)) {
					cout<<"Yes\n";
					for(int i=1;i<=n-m;i++) {
						cout<<ans[i]<<" ";
					}
					cout<<"\n";
				}
				else {
					cout<<"No\n";
				}
			}
			else {
				if(n==m) {
					flag=true;
					for(int i=1;i<=n;i++) {
						if(a[i]!=b[i]) {
							flag=false;
							break;
						}
					}
					if(flag) {
						cout<<"Yes\n\n";
					}
					else {
						cout<<"No\n";
					}
				}
				else {
					cout<<"No\n";
				}
			}
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

0 1
5 3 
1 0 0 1 0
0 0 1
*/
