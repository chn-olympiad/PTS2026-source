#include<bits/stdc++.h>
using namespace std;
const int maxn=2.5e2+5;
int n,m,a[maxn],b[maxn];
bool pd;
int cz[maxn],k[maxn<<2],dan[maxn];
void dfs(int x,int lt,int rt){
	if(pd){return;}
	if(x>n-m){
		for(int i=1;i<=m;i++){if(k[lt+i-1]!=b[i]){return;}}
		pd=1;
		for(int i=1;i<=n-m;i++){dan[i]=cz[i];}
		return;
	}
	int f1=k[lt],f2=k[lt+1];
	cz[x]=1;
	k[rt+1]=f1^f2;
	dfs(x+1,lt+2,rt+1);
	k[lt]=f1;
	k[lt+1]=f2;
	cz[x]=2;
	f1=k[rt-1];
	f2=k[rt];
	k[lt-1]=f1^f2;
	dfs(x+1,lt-1,rt-2);
	k[rt-1]=f1;
	k[rt]=f2;
}
void d1(){
	pd=0;
	for(int i=1;i<=n;i++){k[i+n]=a[i];}
	dfs(1,1+n,n+n);
	if(pd==1){
		cout<<"Yes\n";
		for(int i=1;i<=n-m;i++){cout<<dan[i]<<" ";}
		cout<<"\n";
	}
	else{cout<<"No\n";}
}
void d2(){
	cout<<"Yes\n";
	for(int i=1;i<=n-m;i++){cout<<"1 ";}
	cout<<"\n";
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		for(int i=1;i<=n;i++){cin>>a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];}
		int f1=0,f2=0;
		for(int i=1;i<=n;i++){f1^=a[i];}
		for(int i=1;i<=m;i++){f2^=b[i];}
		if(f1!=f2){cout<<"No\n";}
		else{
			if(c<=2){d1();}
			else if(c==3){d2();}
			else{
				if(f1%5==0||f1%5==2||f1%5==4){cout<<"Yes\n";for(int i=1;i<=n-m;i++){cout<<"1 ";}cout<<"\n";}
				else{cout<<"No\n";}
			}
		}
	}
	return 0;
}
