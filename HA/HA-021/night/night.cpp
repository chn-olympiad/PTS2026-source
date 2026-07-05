#include<bits/stdc++.h>
#define int long long

using namespace std;
const int N=666;
int a[N],b[N];
int n,m,t,c;
int h[N],d[N];
int pd=0;
int js;

void check(int x){
	if(pd)	return;
	if(x==js){
		int l=1+n,r=2*n;
		for(int i=1;i<=n;i++)	d[l+i-1]=a[i];
		for(int i=1;i<=js;i++){
			if(h[i]==1){
				int tzl=d[l],mdz=d[l+1];
				l+=2;	r++;
				d[r]=tzl^mdz;
			}
			else{
				int tzl=d[r],mdz=d[r-1];
				r-=2;	l--;
				d[l]=tzl^mdz;
			}
		//////////	cout<<endl;	for(int i=l;i<=r;i++)	cout<<d[i]<<" ";	cout<<endl;
		}
		for(int i=1;i<=m;i++){
			if(b[i]!=d[l+i-1])	return;
		}
		pd=1;
		cout<<"Yes"<<endl;
		for(int i=1;i<=js;i++)	cout<<h[i]<<" ";
			/////	cout<<"d:";
		////	for(int i=1;i<=m;i++)	cout<<d[l+i-1]<<" ";
		cout<<endl;
		return;
	}
	x++;
	h[x]=1;
	check(x);
	h[x]=2;
	check(x);
	return;
}

void exp(){
	int fin=0;
	for(int i=1;i<=n;i++)	fin=fin^a[i];
	if(fin==b[1]){
		cout<<"Yes"<<endl;
		for(int i=1;i<=(n-m);i++)	cout<<"1 ";
		cout<<endl;
	}
	else	cout<<"No";
	return;
}

void solve(){
	//////	cout<<"ans:";
	cin>>n>>m;
	for(int i=1;i<=n;i++)	cin>>a[i];
	for(int i=1;i<=m;i++)	cin>>b[i];
	if(c==3){
		exp();
		return;
	}
	js=n-m;	pd=0;
	check(0);
	if(!pd)	cout<<"No"<<endl;
	////////	cout<<endl;
	return;
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)	solve();
	return 0;
}
