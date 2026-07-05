#include <bits/stdc++.h>
using namespace std;
#define int long long
#define inf 0x3f3f3f3f3f3f3f3fll
#define For(i,l,r) for(int i=(l);i<=(r);++i)
#define Rof(i,l,r) for(int i=(l);i>=(r);--i)
namespace cjr2010{
	int SUB;
	namespace SUB1{
		int n,m,a[20],b[20];
		void MAIN1(){
			cin>>n>>m;
			For(i,1,n) cin>>a[i];
			For(i,1,m) cin>>b[i];
			For(s,0,(1<<(n-m))-1){
				list<int> q;
				For(i,1,n) q.push_back(a[i]);
				For(i,1,n-m){
					if(s&(1<<(i-1))){
						int x=q.front();q.pop_front();
						int y=q.front();q.pop_front();
						q.push_back(x^y);
					}
					else{
						int x=q.back();q.pop_back();
						int y=q.back();q.pop_back();
						q.push_front(x^y);
					}
				}
				bool flag=1;
				For(i,1,m){
					int x=q.front();q.pop_front();
					if(x!=b[i]){flag=0;break;}
				}
				if(flag){
					cout<<"Yes\n";
					For(i,1,n-m){
						if(s&(1<<(i-1))) cout<<"1 ";
						else cout<<"2 ";
					}
					cout<<"\n";
					return ;
				}
			}
			cout<<"No\n";
		}
		void _MAIN1(){}
		int T;
		void MAIN(){
			cin>>T;
			For(_,1,T) MAIN1(),_MAIN1();
		}
	}
	namespace SUB2{
		const int N=255;
		int n,m,a[N],b[N];
		void MAIN1(){
			cin>>n>>m;
			For(i,1,n) cin>>a[i];
			For(i,1,m) cin>>b[i];
			{int x=0;
			For(i,1,n) x^=a[i];
			For(i,1,m) x^=b[i];
			if(x){cout<<"No\n";return ;}}
			cout<<"Yes\n";
			For(i,1,n-m) cout<<"1 ";
			cout<<"\n";
		}
		void _MAIN1(){}
		int T;
		void MAIN(){
			cin>>T;
			For(_,1,T) MAIN1(),_MAIN1();
		}
	}
	namespace SUB3{
		const int N=255;
		int n,m,a[N],s[N],b[N];
		void MAIN1(){
			cin>>n>>m;
			For(i,1,n) cin>>a[i],s[i]=s[i-1]^a[i];
			For(i,1,m) cin>>b[i];
			{int x=0;
			For(i,1,n) x^=a[i];
			For(i,1,m) x^=b[i];
			if(x){cout<<"No\n";return ;}}
			For(l,1,n){
				For(r,l,n){
					if((s[r]^s[l-1])==b[1]){
						vector<array<int,2>> ans;
						ans.clear();
						int x=l-1,y=n-r;
						while(max(x,y)>=2){
							if(x>=2) ans.push_back({x/2,1}),y+=x/2,x%=2;
							if(y>=2) ans.push_back({y/2,2}),x+=y/2,y%=2;
						}
						if(x+y!=1) continue;
						if(x==1) x=0,y=r-l+1;
						else x=r-l+1,y=0;
						while(max(x,y)>=2){
							if(x>=2) ans.push_back({x/2,1}),y+=x/2,x%=2;
							if(y>=2) ans.push_back({y/2,2}),x+=y/2,y%=2;
						}
						if(x+y!=1) continue;
						if(x==1){
							cout<<"Yes\n";
							for(array<int,2> i:ans) For(_,1,i[0]) cout<<i[1]<<" ";
							cout<<"\n";
							return ;
						}
					}
					if((s[r]^s[l-1])==b[2]){
						vector<array<int,2>> ans;
						ans.clear();
						int x=l-1,y=n-r;
						while(max(x,y)>=2){
							if(x>=2) ans.push_back({x/2,1}),y+=x/2,x%=2;
							if(y>=2) ans.push_back({y/2,2}),x+=y/2,y%=2;
						}
						if(x+y!=1) continue;
						if(x==1) x=0,y=r-l+1;
						else x=r-l+1,y=0;
						while(max(x,y)>=2){
							if(x>=2) ans.push_back({x/2,1}),y+=x/2,x%=2;
							if(y>=2) ans.push_back({y/2,2}),x+=y/2,y%=2;
						}
						if(x+y!=1) continue;
						if(y==1){
							cout<<"Yes\n";
							for(array<int,2> i:ans) For(_,1,i[0]) cout<<i[1]<<" ";
							cout<<"\n";
							return ;
						}
					}
				}
			}
			cout<<"No\n";
		}
		void _MAIN1(){}
		int T;
		void MAIN(){
			cin>>T;
			For(_,1,T) MAIN1(),_MAIN1();
		}
	}
	void MAIN(){
		cin>>SUB;
		if(SUB<=2){SUB1::MAIN();return ;}
		if(SUB<=3){SUB2::MAIN();return ;}
		if(SUB<=6){SUB3::MAIN();return ;}
		SUB2::MAIN();
	}
}
signed main(){
	freopen("night.in","r",stdin),freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);cjr2010::MAIN();
	return 0;
}