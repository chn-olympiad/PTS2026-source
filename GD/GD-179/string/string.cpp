#include<bits/stdc++.h>
#define ll long long 

using namespace std ;

const ll N=1e6+10 ;
ll n,k ;
char s[N] ;
char t[N] ;

ll pre[N] ;
ll dp[N] ; 

/*
void solve2() {
	if(k<n*(n-1)/2+(n-1)) {
		cout<<"Impossible"<<endl ;
		return ;
	}
	ll m=n ;
	for(int i=1;i<=m;i++) t[i]='0' ;
	k-=n*(n-1)/2+(n-1);
	while(k>=n-1) {
		k-=n-1 ;
		t[++m]='0' ;
	}
	while(1) {
		if(k==0) {
			for(int i=1;i<=m;i++) {
				cout<<t[i] ;
			}
			cout<<endl ;
			
			cout<<"must del "<<m<<endl ;
	
			return ;
		}
		t[++m]='1' ;
		
		ll pos=0 ;
		for(int i=1;i<=n-1;i++) {
			if(i*(i+1)/2<=k) {
				pos=i ;
			}
			else break ;
		} 
		
		k-=pos*(pos+1)/2 ;
		while(pos--) {
			t[++m]='0' ;
		}
	}
	cout<<"must del "<<m<<endl ;
	
	return ;
}
*/

const ll inf = 1e9 ;
ll min(ll x,ll y) {
	return x<y?x:y ;
}
ll mk[N] ;

void solve3() {
	if(k<n*(n-1)/2+(n-1)) {
		cout<<"Impossible"<<endl ;
		return ;
	}
	ll m=n ;
	for(int i=1;i<=m;i++) t[i]='0' ;
	if(k==(n-1)*n/2+(n-1)) {
		for(int i=1;i<=m;i++) {
			cout<<t[i] ;
		}
		cout<<endl ;
		return ;
	}
	ll val=(n-1)*n/2+(n-1) ;
	
	for(int i=1;i<=k;i++) pre[i]=0 ; 
	for(int i=1;i<=k;i++) dp[i]=inf ;
	dp[val]=m ;//值为val的长度为m ; 
	pre[val]=0 ;
	for(int i=n+1;val+(i-n)*(n-1)<=k;i++) {
		dp[val+(i-n)*(n-1)]=i ;
		pre[val+(i-1)*(n-1)]=0 ;
	} 
	
	for(int i=(n-1)*n/2+(n-1);i<=k;i++) {//k
		ll sit=1 ;
		for(int j=1;(j+1)*j/2+i<=k&&j<n;j++) {//sqk
			ll tmp=dp[i]+j+1 ;//j+1是实际附上的值 
			if(tmp<=dp[i+(j+1)*j/2]) {
				dp[i+j*(j+1)/2]=min(dp[i+(j+1)*j/2],dp[i]+j+1) ; 
				pre[i+(j+1)*j/2]=i ;
			}
			sit=j+1 ;
		}
		if(sit>=n) {
			while(i+val+(sit-n)*(n-1)<=k) {
				ll tmp=dp[i]+sit+1 ;
				if(tmp<=dp[i+val+(sit-n)*(n-1)]) {
					dp[i+val+(sit-n)*(n-1)]=min(dp[i+val+(sit-n)*(n-1)],dp[i]+sit+1) ; 
					pre[i+val+(sit-n)*(n-1)]=i ;
				}
				sit++ ;
			}
		}
	}
	
	/*
	for(int i=1;i<=k;i++) {
		if(dp[i]!=0) 
		{
			cout<<"dp["<<i<<"]"<<" is "<<dp[i]<<endl ;	
		} 
	} */
	
	
//	cout<<"the ans "<<endl ; 
//	cout<<dp[k]<<endl ;
	for(int i=1;i<=dp[k];i++) {
		mk[i]=0 ;
	}
	ll sit=k ;
	while(sit>0) {
		t[dp[pre[sit]]+1]='1' ;
		mk[dp[pre[sit]]+1]=1 ;
		for(int j=dp[pre[sit]]+2;j<=dp[sit];j++) {
			t[j]='0' ;
			mk[j]=1 ;
		}
		sit=pre[sit] ;
//		cout<<"this is sit val and presit"<<sit<<" "<<pre[sit]<<endl ;
	}
//	cout<<"we are to change "<<endl ;
//	for(int i=1;i<=dp[k];i++) {
//		if(mk[i]==0) {
//			cout<<i<<endl ;	
//		}
//	}
	
	t[1]='0' ;
	for(int i=1;i<=dp[k];i++) {
		cout<<t[i] ;
	}
	cout<<endl ;
	return ;
}

void solve() {
	
	cin>>n>>k ;
	scanf("%s",s+1) ;
	ll flag=1 ;
	for(int i=1;i<=n;i++) {
		if(s[i]=='1') {
			flag=0 ; break ;
		}
	}
	if(flag==1) {
//		solve2() ;//all are 0 ; 
		solve3() ;
		return ;
	}
	
}

ll T,c ;

int main() {
	freopen("string.in","r",stdin) ;
	freopen("string.out","w",stdout) ; 
	cin>>c>>T ;
	while(T--) solve() ;
	
	return 0 ;
}
/*

0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000
*/
