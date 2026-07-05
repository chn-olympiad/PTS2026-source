#include<bits/stdc++.h>
using namespace std;
const int N=210,M=1e5+10;
int n,k,s[N];
inline bool checka(){
	return (n<=15);
}
int t[N],ans[M];
inline bool check(int d){
	for(int i=0;i<(1<<d);i++){
		for(int j=0;j<d;j++) t[j+1]=(i>>j)&1;
		bool f=0;
		for(int j=1;j+n-1<=d;j++){
			bool ff=1;
			for(int k=1;k<=n;k++){
				if(s[k]!=t[j+k-1]){
					ff=0;
					break;
				}
			}
			if(ff){
				f=1;
				break;
			}
		}
		if(!f) continue;
		int cnt=0;
		for(int l=1;l<=d;l++){
			for(int r=l;r<=d;r++){
				int len=r-l+1;
				for(int i=1;i<=n;i++){
					if(len<i){
						cnt++;
						break;
					}
					if(t[l+i-1]>s[i]) break;
					if(t[l+i-1]<s[i]){
						cnt++;
						break;
					}
				}
			}
		}
		if(cnt==k){
			for(int j=1;j<=d;j++) ans[j]=t[j];
			return 1;
		}
	}
	return 0;
}
int ll=0,rr=0;
inline bool checkb(){
	ll=0;
	while(ll<n&&s[ll+1]==0) ll++;
	return (ll==n);
}
inline bool checkd(){
	ll=0;
	while(ll<n&&s[ll+1]==0) ll++;
	rr=n+1;
	while(rr>1&&s[rr-1]==1) rr--;
	if(rr==ll+1) return 1;
	return 0;
}
int mn=-1;
inline void check2(int h){
	int lst=k-(2*n+1+h)*h/2;
	for(int c=0;;c++){
		if(h*c>lst) break;
		if(h*c+c*(c+1)/2<lst) continue;
		for(int i=0;i<(1<<c);i++){
			for(int j=0;j<c;j++) t[j+1]=(i>>j)&1;
			int cnt=0;
			for(int l=1;l<=c;l++){
				for(int r=l;r<=c;r++){
					int len=r-l+1;
					for(int i=1;i<=n;i++){
						if(len<i){
							cnt++;
							break;
						}
						if(t[l+i-1]>s[i]) break;
						if(t[l+i-1]<s[i]){
							cnt++;
							break;
						}
					}
				}
			}
			if(cnt==lst){
				if(mn==-1||h+n+c<mn){
					mn=h+n+c;
					for(int i=1;i<=h;i++) ans[i]=0;
					for(int i=h+1;i<=h+n;i++) ans[i]=s[i-h];
					for(int i=h+n+1;i<=h+n+c;i++) ans[i]=t[i-h-n];
				}
			}
		}
	}
	
}
int dp[M],ed[M],to[M];
void MAIN(){
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		char p;cin>>p;s[i]=p-'0';
	}
	if(checkb()){
		for(int i=0;i<=k;i++) dp[i]=-1;
		int l=n;
		if(n==1){
			cout<<"Impossible\n";
			return;
		}
		while((2*l-n+2)*(n-1)/2<=k){
			dp[(2*l-n+2)*(n-1)/2]=l;ed[(2*l-n+2)*(n-1)/2]=l;to[(2*l-n+2)*(n-1)/2]=0;
			l++;
		}
		l--;
		for(int i=1;i<=l;i++){
			int t=i*(i+1)/2;
			if(i>=n) t=(2*i-n+2)*(n-1)/2;
			for(int j=1;j+t<=k;j++){
				if(dp[j]==-1) continue;
				if(dp[j+t]==-1||dp[j+t]>dp[j]+1+i){
					dp[j+t]=dp[j]+1+i;ed[j+t]=i;to[j+t]=j;
				}
			}
		}
		if(dp[k]==-1){
			cout<<"Impossible\n";
			return;
		}
		while(k){
			for(int i=1;i<=ed[k];i++) cout<<0;
			k=to[k];
			if(k) cout<<1;
		}
		cout<<'\n';
		return;
	}
	if(checkd()){
		k=(k-n+1);
		if(k<0){
			cout<<"Impossible\n";
			return;
		}
		return;
		int l=0;mn=-1;
		while(l*(2*n+1+l)/2<=k){
			check2(l);
			l++;
		}
		//l--;
		//check2(l);
		//if(l>=1) check2(l-1);
		//if(l>=2) check2(l-2);
		if(mn==-1){
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<=mn;i++) cout<<ans[i];
		cout<<'\n';
		return;
	}
	if(checka()){
		for(int i=n;i<=15;i++){
			if(check(i)){
				for(int j=1;j<=i;j++) cout<<ans[j];
				cout<<'\n';
				return;
			}
		}
		cout<<"Impossible\n";
		return;
	}
	
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c,t;cin>>c>>t;
	while(t--) MAIN();
	return 0;
}
