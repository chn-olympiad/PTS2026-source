#include<bits/stdc++.h>
#define ll long long
#define mod 98244353
using namespace std;
const int maxN=500001;
int f[maxnN];
void init(int x){
	for(int i=1;i<=x;i++){
		f[i]=i;
	}
}
int getf(int x){
	if(f[x]==x) return x;
	else return f[x]=getf(f[x]);
}
void merge(int x,int y){
	int fx=getf(x),fy=getf(y);
	if(fx==fy) return;
	else f[fx]=fy;
}
int main(){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	int n,m;
	cin>>n;
	init(n);
	while(m--){
		int a,b;
		cin>>a>>b;
		merge(a,b);
	}
	int q;
	cin>>q;
	while(q--){
		int a,b;
		cin>>a>>b;
		if(getf(a)==getf(b)){
			cout<<"Yes"<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}
