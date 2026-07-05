#include<iostream>
#include<algorithm>
#include<cstring>
#include<vector>

#define ll long long

using namespace std;

const int N=255;

int c,t,n,m;

int a[N],b[N];

int cz[N*5],x[N],flag=0,head,tail;

void dfs(int i){
	if(flag) return ;
	if(i==n-m){
		for(int j=head;j<=tail;j++){
			if(cz[j]!=b[j-head+1]) return ;
		}
		cout<<"Yes\n";
		flag=1;
		for(int j=1;j<=n-m;j++){
			cout<<x[j]<<" ";
		}
		cout<<"\n";
		return ;
	}
	int cc[N*5]={};
	int hh=head,tt=tail;
	for(int i=head;i<=tail;i++){
		cc[i]=cz[i];
	}
	x[i+1]=1;
	tail++;
	cz[tail]=cz[head]^cz[head+1];
	head+=2;
	dfs(i+1);
	head=hh;
	tail=tt;
	for(int i=head;i<=tail;i++){
		cz[i]=cc[i];
	}
	x[i+1]=2;
	head--;
	cz[head]=cz[tail]^cz[tail-1];
	tail-=2;
	dfs(i+1);
	head=hh;
	tail=tt;
	for(int i=head;i<=tail;i++){
		cz[i]=cc[i];
	}
}

int main(){
	//freopen(
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		int xx=0;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			xx^=a[i];
			cz[i+200]=a[i];
		}
		head=201,tail=200+n;
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(n-m>=50){
			if(m==1){
				if(xx==b[1]) {
					cout<<"Yes\n";
				for(int i=1;i<=n-1;i++) cout<<1;
				cout<<"\n";
				}else cout<<"No\n";
			}
			else cout<<"No\n";
			continue;
		}
		flag=0;
		dfs(0);
		if(!flag) cout<<"No\n";
	}
	
	return 0;
}

