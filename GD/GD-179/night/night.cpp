#include<bits/stdc++.h>
#define ll long long 

using namespace std ;

const ll N=1e6+10 ;

ll n,m ;
ll a[N],b[N] ;
ll pf[N] ;
ll op[N] ;
ll ans[N] ;

void solve() {
	cin>>n>>m ;
	for(int i=1;i<=n;i++) cin>>a[i] ;//a is old ; 
	for(int i=1;i<=m;i++) cin>>b[i] ;
	if(m==1&&n>15) {
		ll sum=0 ;
		for(int i=1;i<=n;i++) sum^=a[i] ;
		if(sum==b[1]) {
			cout<<"Yes"<<endl ;
			for(int i=1;i<=n-m;i++) {
				cout<<"1 " ;
			}
			cout<<endl ;
		}
		else {
			cout<<"No"<<endl ;
			return ;
		}
		return ;
	}
	/*
	if(m==2&&n>15) {
		ll sum=0 ;
		for(int i=1;i<=n;i++) {
			sum^=a[i] ;
		}
		ll ok=0 ;
		for(int i=1;i<=n;i++) {
			ll A=i-1 ,B=n-i ;
			if(a[i]==b[1]&&(sum^a[i])==b[2]) {
				if((A+2*B-2)%3==0&&(2*A+B-1)%3==0) {
					ok=1 ;
				}
			}
			if(a[i]==b[2]&&(sum^a[i])==b[1]) {
				if((B+2*A-2)%3==0&&(2*B+A-1)%3==0) {
					ok=1 ;
				}
			}
		}
		if(ok==1) {
			cout<<"Yes"<<endl ;
			for(int i=1;i<=n-m;i++) {
				cout<<"1 " ;
			}
			cout<<endl ;
			return  ;
		}
		else {
			cout<<"No"<<endl ;
			return ;
		}
	}
	*/
	deque<ll> dq ;
	ll ok=0 ;
	for(ll i=0;i<pf[n-m];i++) {
		for(int j=1;j<=n-m;j++) {
			if((i&pf[j-1])==0) op[j]=0 ;
			else op[j]=1 ;
		}
		dq.clear() ;
		for(int j=1;j<=n;j++) {
			dq.push_back(a[j]) ;
		}
//		if(op[1]==1&&op[2]==0&&op[3]==1&&op[4]==0&&op[5]==0) cout<<"each case "<<endl ;
//		for(int j=1;j<=n-m;j++) {
//			cout<<op[i]<<" " ;
//		}
//		cout<<endl ;
		for(int j=1;j<=n-m;j++) {
			if (op[j] == 0) {
                ll x = dq.front(); dq.pop_front();
                ll y = dq.front(); dq.pop_front();
                dq.push_back(x ^ y);
            } else if (op[j] == 1) {
                ll x = dq.back(); dq.pop_back();
                ll y = dq.back(); dq.pop_back();
                dq.push_front(x ^ y);
            }
		}
		ll match=1 ;
//		cout<<"case "<<endl ;
//		for(int j=0;j<m;j++) {
//			cout<<dq[j]<<" " ;
//		}
//		cout<<endl ;
		for(int j=0;j<m;j++) {
			if(dq[j]!=b[j+1]) {
				match=0 ;
			}
		} 
		if(match) {
			ok=1 ;
			for(int j=1;j<=n-m;j++) {
				ans[j]=op[j]+1 ;
			}
			break ;
		}
	}
	if(ok) {
		cout<<"Yes"<<endl ;
		for(int i=1;i<=n-m;i++) {
			cout<<ans[i]<<" " ;
		}
		cout<<endl ;
	}
	else {
		cout<<"No"<<endl ;
	}
	return ;
}

ll c,T ;

int main() {
	freopen("night.in","r",stdin) ;
	freopen("night.out","w",stdout) ;
	cin>>c>>T ;
	pf[0]=1 ;
	for(int i=1;i<=40;i++) pf[i]=pf[i-1]*2 ;
	while(T--) solve() ;
	
	return 0 ;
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
*/
