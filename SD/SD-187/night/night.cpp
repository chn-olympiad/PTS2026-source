#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define si signed
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define inl inline
#define ull ui long long
#define ui unsigned
#define at(x,y) for(auto x:y)
#define lll __int128
#define pb push_back
#define eb emplace_back
#define eush emplace 
#define pii pair<int,int>
#define prr make_pair
#define fi first
#define se second
#define pf push_front
#define pof pop_front
#define pob pop_back
using namespace std;
const int N=255;
int a[N],b[N],suma[N],siz[N],res[N];
bool f[N][N][2];
pii lst[N][N][2];
inl void solve(){
	int n,m;
	cin>>n>>m;
	rep(i,1,n) cin>>a[i];
	rep(i,1,m) cin>>b[i];
	bool flag=n>=3&&m>=3&&a[1]==1&&a[2]==1&&a[3]==1&&b[1]==1&&b[2]==1&&b[3]==1;
	rep(i,4,n) flag&=!(a[i]&1);
	rep(i,4,n) flag&=!(a[i]&1);
	if(m==1){
		int sum=0;
		rep(i,1,n) sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes"<<endl;
			rep(i,1,n-m) cout<<1<<' ';
			cout<<endl;
		}else cout<<"No"<<endl;
		return;
	}
	if(flag){
		rep(i,1,n) suma[i]=suma[i-1]^a[i];
		rep(i,0,n)
			rep(j,0,m){
				f[i][j][0]=f[i][j][1]=0;
				lst[i][j][0]=lst[i][j][1]=prr(0,0);
			}
		f[0][0][0]=1;
		rep(i,1,n)
			rep(j,1,min(i,m))
				rep(l,0,i-1)
					rep(o,0,1)
						if((i-l)%3==1&&(i-l!=1||!o)&&(suma[i]^suma[l])==b[j]&&f[l][j-1][o]&&!f[i][j][o||i-l!=1]){
							f[i][j][o||i-l!=1]=f[l][j-1][o];
							lst[i][j][o||i-l!=1]=prr(l,o);
						}
		if(f[n][m][0]||f[n][m][1]){
			cout<<"Yes"<<endl;
			int cnt=0,nowi=n,nowo=0,nowj=m;
			if(!f[n][m][0]) nowo=1;
			while(nowi){
				int p=lst[nowi][nowj][nowo].fi;
				siz[++cnt]=nowi-p;
				nowo=lst[nowi][nowj][nowo].se;
				nowi=p;
				--nowj;
			}
//			rep(i,1,cnt) cout<<siz[i]<<' ';
//			cout<<endl;
			rep(i,1,cnt)
				if(siz[i]==4)
					rep(i,1,2) cout<<2<<' ';
				else if(siz[i]==7){
					rep(i,1,3) cout<<2<<' ';
					cout<<1<<' ';
					cout<<2<<' ';
				}else if(siz[i]!=1){
					rep(i,1,2) cout<<2<<' ';
					cout<<1<<' ';
					rep(i,1,2) cout<<2<<' ';
					rep(j,1,(siz[i]-7)/3){
						cout<<2<<' ';
						cout<<1<<' ';
						cout<<2<<' ';
					}
				}
			per(i,cnt,1)
				if(siz[i]!=1) cout<<1<<' ';
			cout<<endl;
		}else cout<<"No"<<endl;
		return;
	}
	if(n-m<=16){
		rep(i,0,(1ll<<n-m)-1){
			deque<int>dq;
			rep(j,1,n) dq.pb(a[j]);
			rep(j,1,n-m)
				if(i>>j-1&1){
					int x=dq.back();
					dq.pob();
					int y=dq.back();
					dq.pob();
					dq.pf(x^y);
				}else{
					int x=dq.front();
					dq.pof();
					int y=dq.front();
					dq.pof();
					dq.pb(x^y);
				}
			rep(j,1,m){
				res[j]=dq.front();
				dq.pof();
			}
			bool flag=1;
			rep(j,1,m)
				if(res[j]!=b[j]) flag=0;
			if(flag){
				cout<<"Yes"<<endl;
				rep(j,1,n-m)
					if(i>>j-1&1) cout<<2<<' ';
					else cout<<1<<' ';
				cout<<endl;
				return;
			}
		}
		cout<<"No"<<endl;
		return;
	}
	cout<<"No"<<endl;
}
si main(){
	fp("night");
	fst;
	int myddx,t;
	cin>>myddx>>t;
	while(t--) solve();
	return 0;
}
/*
1:gunmu
4:22     1
7:22212    1
10:22122212     1
13:22122212212   1
*/
