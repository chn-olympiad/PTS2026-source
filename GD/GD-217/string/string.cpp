#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int FID,T;
int n,k,cnt;
string s;
int t[N];
bool dfs(int x,int m,int bl) {
	if(x>m) {
		if(!bl) return false;
		int js=0;
		for(int i=1;i<=m;i++) {
			for(int j=0;j<n&&i+j<=m;j++) {
				if(j==n-1&&t[i+j]==s[j]-'0') break;
				if(t[i+j]==s[j]-'0') js++;
				if(js>k) return false;
				if(t[i+j]>s[j]-'0') break;
				if(t[i+j]<s[j]-'0') {
					js+=m+1-i-j;
					if(js>k) return false;
					break;
				}
			}
		}
		if(js==k) {
			for(int i=1;i<=m;i++) cout<<t[i];
			cout<<"\n";
			return true;
		}
		else return false;
	}
	if(!bl&&x+n-1>m) return false;
	if(x+n-1<=m) {
		for(int i=x;i<=x+n-1;i++) t[i]=s[i-x]-'0';
		if(dfs(x+n,m,1)) return true;
	}
	t[x]=0;
	if(dfs(x+1,m,bl)) return true;
	t[x]=1;
	if(dfs(x+1,m,bl)) return true;
	return false;
}
int main() {
	freopen("string.in","r",stdin);
//	freopen("string2.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>FID>>T;
	while(T--) {
		cin>>n>>k;
		cin>>s;
		if(n==1&&s[0]=='0'){
			if(k>0) cout<<"Impossible\n";
			continue;
		}
		cnt=n-1;
		for(int i=1;i<n;i++)
			for(int k=0;k+i<n;k++) {
				if(s[k]==s[i+k]&&k+i!=n-1)continue;
				if(s[k]<s[i+k])cnt+=k;
				else cnt+=n-i;
				break;
			}
		if(cnt==k) {
			cout<<s<<"\n";
			continue;
		}
		if(cnt>k) {
			cout<<"Impossible\n";
			continue;
		}
		if(FID<=3) {
			for(int i=n+1;i<=20;i++)
				if(dfs(1,i,0)) break;
		}
		if(4<=FID&&FID<=6) {
			int x=k-cnt,js=n-1;
			cout<<x<<"\n";
			cout<<s;
			while(x) {
				if(x>=js) {
					x-=js;
					js++;
					if(js>n-1) js=n-1;
					cout<<"0";
				}
				else {
					js=1;
					cout<<"1";
				}
			}
			cout<<"\n";
		}
	}
}
