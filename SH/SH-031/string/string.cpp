#include<bits/stdc++.h>
using namespace std;
#define int long long
#define inf ((long long)(1e9))
#define N 2100
int c,t,n,k,a[N],b[N],dp[N],from[N];
string s;
inline void sub1(){
	cin>>n>>k>>s;
	for(int i=1;i<=n;i++){
		a[i]=s[i-1]-'0';
	}
	for(int len=1;len<=15;len++){
		for(int i=1;i<=(1LL<<len)-1;i++){
			for(int j=1;j<=len;j++){
				if((1LL<<j-1)&i){
					b[j]=1;
				}
				else{
					b[j]=0;
				}
			}
			int flag=0;
			for(int j=1;j<=len-n+1;j++){
				int now=1;
				for(int k=1;k<=n;k++){
					now&=(a[k]==b[j+k-1]);
				}
				flag|=now;
			}
			if(flag){
				int cnt=0;
				for(int j=1;j<=len;j++){
					for(int k=j;k<=min(len,j+n-1);k++){
						if(a[k-j+1]!=b[k]){
							if(a[k-j+1]<=b[k]){
								break;
							}
							else{
								cnt+=len-k+1;
								break;
							}
						}
						cnt+=(k-j+1<=n-1);
					}
				}
				if(cnt==k){
					for(int i=1;i<=len;i++){
						cout<<b[i];
					}
					cout<<'\n';
					return ;
				}
			}
		}
	}
	cout<<"Impossible"<<'\n';
	return ;
}
inline int d(int x){
	if(x<=n-1){
		return x*(x+1)/2;
	}
	return (x-n+1)*(n-1)+(n-1)*n/2;
}
inline int exd(int x){
	return (x-n+1)*(x-n+2)/2;
}
inline void sub2(){
	cin>>n>>k>>s;
	for(int i=1;i<=k;i++){
		dp[i]=0;
		from[i]=0;
	}
	for(int i=n;d(i)<=k;i++){
		dp[d(i)]=i;
		from[d(i)]=0;
	}
	for(int i=1;i<=k;i++){
		if(dp[i]==0){
			dp[i]=inf;
		}
		for(int j=1;d(j)<=i-1;j++){
			if(dp[i-d(j)]+j+1<=dp[i]){
				from[i]=i-d(j);
				dp[i]=dp[i-d(j)]+j+1;
			}
		}
	}
	dp[0]=-1;
	if(dp[k]!=inf){
		int f=k;
		while(f){
			for(int i=1;i<=dp[f]-dp[from[f]]-1;i++){
				cout<<0;
			}
			f=from[f];
			if(f!=0){
				cout<<1;
			}
		}
		cout<<'\n';
	}
	else{
		cout<<"Impossible"<<'\n';
	}
	return ;
}
inline void pp(int cnt,int c){
	for(int i=1;i<=cnt;i++){
		cout<<c;
	}
	return ;
}
inline void sub3(){
	cin>>n>>k>>s;
	for(int i=1;i<=150;i++){
		int ex=i*(i+1)/2-k;
		if(ex<=i-n+1&&ex>=1){
			pp(i-n-ex+1,0);
			pp(n,1);
			pp(ex-1,0);
			cout<<'\n';
			return ;
		}
	}
	cout<<"Impossible"<<'\n';
	return ;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin>>c>>t;
	while(t--){
		if(c<=3){
			sub1();
		}
		else if(c<=6){
			sub2();
		}
		else if(c<=9){
			sub3();
		}
	}
	return 0;
}