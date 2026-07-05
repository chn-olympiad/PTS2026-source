#include<bits/stdc++.h>
#define re register
#define rep(i,a,b) for(re int i=(a);i<=(b);i++)
typedef long long ll;
using namespace std;
const int N=1009;
ll n,m,c1,t;
ll a[N],b[N];
ll cnt,c[1000],l=450,r=449;
ll cc[1000],ccnt; 
bool check(){
//	cout<<c[l]<<c[r]<<l<<" "<<r<<" "<<"qwq"<<endl;
	rep(i,0,m-1){
		if(c[l+i]!=b[i+1]){
			return 0;
		}}
//		rep(i,0,m-1){
//			cout<<c[l+i]<<" "<<b[i+1]<<endl;
//			cout<<(2!=4)<<endl;
//		}cout<<"qwq"<<endl;
		return 1;
}
void bh(ll k){
	if(k==0){
		l+=2;
		r+=1;
		c[r] = c[l-1]^c[l-2];
	}
	else{
		r-=2;
		l-=1;
		c[l] = c[r+1]^c[r+2];
	}
}
void fbh(ll s,ll d,ll f,ll g,ll k){
	if(k==0){
		l-=2;
		c[l]=s;
		c[l+1]=d;
		r-=1;
	}
	else{
		r+=2;
		c[r] = g;
		c[r-1]= f;
		l+=1;
	}
}
bool dfs(ll j){
	if(j==0){
		if(check())return 1;
//		rep(i,1,ccnt)cout<<cc[i]<<" ";
//		cout<<"qwq"<<endl;
	}
	else{
		ll a1,b1,c1,d1;
		a1=c[l],b1=c[l+1],c1=c[r-1],d1=c[r];
		ll jf = (j+a1+b1+c1+d1+1314)%2;
		ll jf2 = jf^1;
//		cout<<jf<<" "<<jf2<<"ewqdw";
		cc[++ccnt]=jf;
		bh(jf);
		if(dfs(j-1))return 1;
		fbh(a1,b1,c1,d1,jf);
		cc[ccnt]=jf2;
		bh(jf2);
		if(dfs(j-1))return 1;
		fbh(a1,b1,c1,d1,jf2);
		ccnt--;
	}
	return 0;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c1>>t;
	while(t--){
		l=450,r=449,ccnt=0;
		cin>>n>>m;
		rep(i,1,n)cin>>a[i],c[++r]=a[i],cnt++;
		rep(i,1,m)cin>>b[i];
		if(n==m){
			bool jk=0;
			rep(i,1,m){
				if(a[i]!=b[i]){
					jk=1;
				}
			}
			if(jk==0){
				cout<<"Yes"<<endl<<endl;
				continue;
			}
			else {
				cout<<"No"<<endl;
				continue;
			}
		}
		if(m==1){
			ll cnt=0;
			rep(i,1,n){
				cnt^=a[i];
			}
			if(cnt==b[1]){
				cout<<"Yes"<<endl;
				rep(i,2,n-1)cout<<" "<<1;
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else{
//			bh(0);bh(0);
//			cout<<check()<<"werfw"<<endl;
			if(dfs(n-m)){
				cout<<"Yes"<<endl;
				cout<<cc[1]+1;
				rep(i,2,ccnt){
					cout<<" "<<cc[i]+1;
				} 
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
	}
	return 0;
} 
//hh,zyz 
//0 5
//2 2
//1 2
//1 2
//3 2
//3 4 2
//6 3
//5 3
//2 3 4 5 6
//6 1 1
//6 1
//1 2 3 4 5 6
//0
//7 2
//3 3 5 6 1 2 8
//11 3



//0 1
//5 3
//2 3 4 5 6
//6 1 1


//0 1
//7 2
//3 3 5 6 1 2 8
//11 3

//0 1
//6 1
// 1 2 3 4 5 6
// 0

//0 1
//7 2
//7 5 4 5 6 5 3
//5 6

//0 1
//7 3
//2 6 0 7 2 0 6
//7 4 4



//0 1
//7 2
//7 5 4 5 6 5 3
//5 6
