#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);i++)
#define for2(i,a,b) for(int i=(a);i<(b);i++)
#define for3(i,a,b) for(int i=(a);i>=(b);i--)
#define for4(i,a) for(auto i:(a))
#define puba push_back
#define pii pair<int,int>
#define mem(a,b) memset((a),(b),sizeof((a)))
#define ll long long
using namespace std;
const int N=5005;
int x,T,n,m,a[N],b[N],c[N],d[N];
bool check(int x){
	for1(i,1,n) c[i]=a[i];
	for2(i,0,n-m){
		if((x>>i)&1){
			int x=c[1]^c[2];
			for1(j,3,n-i) d[j-2]=c[j];
			d[n-i-1]=x;
			swap(c,d);
		}else{
			int x=c[n-i-1]^c[n-i];
			for1(j,1,n-i-2) d[j+1]=c[j];
			d[1]=x;
			swap(c,d);
		}
	}
	for1(i,1,m) if(c[i]!=b[i]) return 0;
	return 1;
}
bool check1(int x){
	for1(i,1,n) c[i]=a[i];
	for2(i,0,n-m){
		for1(j,1,n-i) cout<<c[j]<<"_";
		cout<<"\n";
		if((x>>i)&1){
			int x=c[1]^c[2];
			for1(j,3,n-i) d[j-2]=c[j];
			d[n-i-1]=x;
			swap(c,d);
		}else{
			int x=c[n-i-1]^c[n-i];
			for1(j,1,n-i-2) d[j+1]=c[j];
			d[1]=x;
			swap(c,d);
		}
	}
	for1(i,1,m) if(c[i]!=b[i]) return 0;
	return 1;
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>x>>T;
	while(T--){
		cin>>n>>m;
		for1(i,1,n) cin>>a[i];
		for1(i,1,m) cin>>b[i];
		if(n==m){
			bool flag=1;
			for1(i,1,n) flag&=(a[i]==b[i]);
			if(!flag) cout<<"No\n";
			else cout<<"Yes\n\n";
			continue;
		}
		if(m==1){
			int tot=0;
			for1(i,1,n) tot^=a[i];
			if(tot==b[1]){
				cout<<"Yes\n";
				for2(j,0,n-m){
					cout<<"1 ";
				}cout<<"\n";
			}else cout<<"No\n";
			continue;
		}
		bool flag=1;
		for2(i,0,1<<(n-m)){
			if(check(i)){
				//cout<<"\n_____\n";
				//check1(i);cout<<"\n";
				cout<<"Yes\n";
				for2(j,0,n-m){
					if((i>>j)&1) cout<<"1 ";
					else cout<<"2 ";
				}
				cout<<"\n";
				flag=0;
				break;
			}
		}
		if(flag) cout<<"No\n";
	}
	
	return 0;
}/*
12:53

./checker /home/ZJ-093/桌面/night1.in /home/ZJ-093/桌面/night.out
./checker /home/ZJ-093/桌面/my.in /home/ZJ-093/桌面/night.out

0 1
6 1
1 2 3 4 5 6
0

0 3
6 1
1 2 3 1 2 3
0
6 1
1 2 3 4 5 6
0
7 1
1 2 3 8 1 2 3
8
*/
