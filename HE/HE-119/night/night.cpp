#include<bits/stdc++.h>
#define int long long 
using namespace std;
template<typename T>void read(T&x){
	int f=1;char cc;x=0;
	do{cc=getchar();if(cc=='-')f=-1;}while(!isdigit(cc));
	do{x=x*10+cc-'0';cc=getchar();}while(isdigit(cc));x=x*f;
}
int o,T,n,m,a[2000],b[2000],c[2000];
bool ff=0;
string an;
void dfs(int l,int r,int ll,int rr,int lr,string s){
	if(rr-ll+1<m)return; 
	if(lr==0){
		c[rr]=c[l]^c[r];
		c[l]=-1;c[r]=-1;
	}
	else {
		c[ll]=c[l]^c[r];
		c[l]=-1;c[r]=-1;
	}
	if(rr-ll+1==m){
		bool pp=1;
		for(int i=ll;i<=rr;i++){
			if(c[i]!=b[i-ll+1+10]){
				pp=0;
			}
//			for(int i=1;i<=20;i++){
//				cout<<c[i]<<" ";
//			}
//			cout<<'\n';
//			cout<<c[i]<<" "<<pp<<" "<<i<<'\n';
		}
		if(pp==1){
			ff=1;an=s;
//			cout<<an<<"&&&&";
		}
//		cout<<'\n';
	}
   	int aa=c[ll],aaa=c[ll+1],bb=c[rr],bbb=c[rr-1],be=c[rr+1],bee=c[ll-1];
//	c[7]c[8]c[9]c[10]c[11]c[12]c[13]c[14]c[15]c[16]c[17]c[18]
	dfs(ll,ll+1,ll+2,rr+1,0,s+"1");
//	if(lr==0)c[l]=a[l],c[rr]=0;
//	else c[r]=a[r],c[ll]=0;
	c[ll]=aa,c[ll+1]=aaa,c[rr+1]=be;
	dfs(rr-1,rr,ll-1,rr-2,1,s+"2");
	c[rr]=bb,c[rr-1]=bbb,c[ll-1]=bee;
//	if(rr-ll+1==m){
//		for(int i=ll;i<=rr;i++){
//			if(c[i]!=b[i-11+1+10]){
//				ff=0;return;
//			}
//		}
//	}
}
/*
0 1
7 2
3 3 5 6 1 2 8
11 3
0 1
5 3
2 3 4 5 6
6 1 1
*/
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(o);read(T);
	while(T--){
		int f=1;
		read(n);read(m);
		for(int i=1;i<=n;i++){
			cin>>a[i+10];c[i+10]=a[i+10];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i+10];
			if(a[i+10]!=b[i+10])f=0;
		}
		if(f==1){
			cout<<"Yes\n\n";continue;
		}
		dfs(11,12,13,n+11,0,"1");
		c[11]=a[11],c[12]=a[12],c[n+11]=0;
		dfs(n+9,n+10,10,n+8,1,"2"); 
		if(ff==0)cout<<"No\n";
		else{
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++){
				cout<<an[i]<<" ";
			} 
			cout<<'\n';
		}
		ff=0;
	}
	return 0;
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
/*
0 1
3 2
3 4 2
6 3
*/
