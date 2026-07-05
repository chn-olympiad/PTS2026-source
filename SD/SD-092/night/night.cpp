#include<bits/stdc++.h>
#include<queue>
#define ll long long
#define endl "\n"
#define pe(n) (1ll<<(n))
using namespace std;
const ll N=1e6+5;
bool bg;
ll n,m;
ll C,T;
ll a[N],b[N];
ll an[N];
deque<ll> q;
namespace sub1{
	void sovle(){
		if(n==m){
			for(int i=1;i<=n;i++)
				if(a[i]!=b[i]){
					cout<<"No\n";return;
				}
			cout<<"Yes\n\n";
			return;
		}
		
		for(int i=0;i<pe(n-m);i++){
			for(int j=1;j<=n-m;j++) an[j]=((i>>(j-1))&1);
			q.clear();
			for(int j=1;j<=n;j++) q.push_back(a[j]);
			for(int j=1;j<=n-m;j++){
				if(an[j]){
					ll su1=q.back();q.pop_back();
					ll su2=q.back();q.pop_back();
					q.push_front(su1^su2);
				}
				else{
					ll su1=q.front();q.pop_front();
					ll su2=q.front();q.pop_front();
					q.push_back(su1^su2);
				}
			}
			ll bo=0;
			for(int j=1;j<=m;j++){
				if(b[j]!=q.front()){bo=1;break;}
				q.pop_front();
			}
			if(!bo){
				cout<<"Yes\n";
				for(int j=1;j<=n-m;j++) cout<<an[j]+1<<' ';
				cout<<endl;
				return;
			}
		}
		cout<<"No\n";
	}
}
namespace sub2{
	void sovle(){
		ll ans=0;
		for(int i=1;i<=n;i++) ans^=a[i];
		if(ans==b[1]){
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<' ';cout<<endl;
		}
		else cout<<"No\n";
	}
}
namespace sub3{
	ll g[N],suf[N];
	ll an[N],cc;
	void sovle(){
		ll sum=0;
		for(int i=1;i<=n;i++) g[i]=g[i-1]^a[i],sum^=a[i];
		for(int l=2;l<=n;l++){
			for(int r=l;r<=n;r++){
				if((r-l+1)%3==0 )continue;
				if((r-l+1)%3==1){
					if((g[r]^g[l-1]) !=b[2]||(sum^g[r]^g[l-1])!=b[1])continue;
				}
				else{
					if((g[r]^g[l-1]) !=b[1]||(sum^g[r]^g[l-1])!=b[2])continue;
				}
				if(l-1>=n-r){
					if((l-1-n+r)%3!=1 )continue;
					cout<<"Yes\n";
					cc=0;
					ll zu=l-1,yo=n-r;
					for(int i=1;i<=yo;i++) an[++cc]=1,an[++cc]=2;
					for(int i=1;i<=(zu-yo-1)/3;i++) an[++cc]=1,an[++cc]=1,an[++cc]=2;
					for(int i=1;i<=(r-l+1)/3;i++) an[++cc]=2,an[++cc]=2,an[++cc]=1;
					if((r-l+1)%3==2) an[++cc]=2;
					if(cc!=n-m){
						for(int i=1;i<=n-m;i++) cout<<1<<" ";
						cout<<endl;
						return;
					}
					for(int i=1;i<=cc;i++) cout<<an[i]<<' ';
					cout<<endl;
//					if()
					return;
				}
				else{
					if((n-r-l+1)%3!=2)continue;
					cout<<"Yes\n";
					cc=0;
					ll zu=l-1,yo=n-r;
					for(int i=1;i<=(yo-zu)/3+1;i++) an[++cc]=2,an[++cc]=2,an[++cc]=1;
					yo-=((yo-zu)/3+1)*3;
					for(int i=1;i<=yo;i++) an[++cc]=1,an[++cc]=2;
					for(int i=1;i<=(zu-yo-1)/3;i++) an[++cc]=1,an[++cc]=1,an[++cc]=2;
					for(int i=1;i<=(r-l+1)/3;i++) an[++cc]=2,an[++cc]=2,an[++cc]=1;
					if((r-l+1)%3==2) an[++cc]=2;
					if(cc!=n-m){
						for(int i=1;i<=n-m;i++) cout<<1<<" ";
						cout<<endl;
						return;
					}
					for(int i=1;i<=cc;i++) cout<<an[i]<<' ';
					cout<<endl;
					return;
				}
				
				if((r-l+1)%3==2){
					if((g[r]^g[l-1]) !=b[2]||(sum^g[r]^g[l-1])!=b[1])continue;
				}
				else{
					if((g[r]^g[l-1]) !=b[1]||(sum^g[r]^g[l-1])!=b[2])continue;
				}
				if(l-1>=n-r){
					if((l-1-n+r)%3!=2 )continue;
					cout<<"Yes\n";
					cc=0;
					ll yo=l-1,zu=n-r;
					for(int i=1;i<=(yo-zu)/3+1;i++) an[++cc]=1,an[++cc]=1,an[++cc]=2;
					yo-=((yo-zu)/3+1)*3;
					for(int i=1;i<=yo;i++) an[++cc]=2,an[++cc]=1;
					for(int i=1;i<=(zu-yo-1)/3;i++) an[++cc]=2,an[++cc]=2,an[++cc]=1;
					for(int i=1;i<=(r-l+1)/3;i++) an[++cc]=1,an[++cc]=1,an[++cc]=2;
					if((r-l+1)%3==2) an[++cc]=1;
					if(cc!=n-m){
						for(int i=1;i<=n-m;i++) cout<<1<<" ";
						cout<<endl;
						return;
					}
					for(int i=1;i<=cc;i++) cout<<an[i]<<' ';
					cout<<endl;
					return;
				}
				else{
					if((n-r-l+1)%3!=1)continue;
					cout<<"Yes\n";
					cc=0;
					ll yo=l-1,zu=n-r;
					for(int i=1;i<=yo;i++) an[++cc]=2,an[++cc]=1;
					for(int i=1;i<=(zu-yo-1)/3;i++) an[++cc]=2,an[++cc]=2,an[++cc]=1;
					for(int i=1;i<=(r-l+1)/3;i++) an[++cc]=1,an[++cc]=1,an[++cc]=2;
					if((r-l+1)%3==2) an[++cc]=1;
					if(cc!=n-m){
						for(int i=1;i<=n-m;i++) cout<<1<<" ";
						cout<<endl;
						return;
					}
					for(int i=1;i<=cc;i++) cout<<an[i]<<' ';
					cout<<endl;
					return;
				}
			}
		}
		cout<<"No\n";
	}
}
bool ed;
int main(){
	cin.tie(0),cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	cerr<<((&ed)-(&bg))/1024.0/1024<<endl;
	cin>>C>>T;
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++) cin>>a[i];
		for(int i=1;i<=m;i++) cin>>b[i];
		if(C<=2){sub1::sovle();continue;}
		if(C==3){sub2::sovle();continue;}
		sub3::sovle();
	}
	return 0;
}
// ./checker E:\night2.in E:\night.out
