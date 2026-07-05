#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=3005,inf=1e9+5;
bool ST;
int ID,T,n,m;string s;
int k,l,r,a[N];
bool fl=0;
void dfs(int p){
	if(fl)return;
	if(p>k){
		int res=0;
		for(int i=1;i<=k;i++){
			bool fl=1;
			for(int j=1;i+j-1<=k&&j<=n;j++)
				if(a[i+j-1]>s[j]-'0'){res+=j-1;fl=0;break;}
				else if(a[i+j-1]<s[j]-'0'){res+=k-i+1;fl=0;break;}
			if(fl)res+=min(k-i+1,n-1);
		}
		if(res==m){
			for(int i=1;i<=k;i++)cout<<a[i];
			cout<<'\n';fl=1;
		}
		return;
	}
	if(p>=l&&p<=r)a[p]=s[p-l+1]-'0',dfs(p+1);
	else {
		a[p]=0,dfs(p+1);
		if(fl)return;
		a[p]=1,dfs(p+1);
	}
}
int f[N],pr[N],t[N],w[N];
void print(int j,bool x){
	if(!j)return;
	if(x)cout<<1;
	for(int i=1;i<=t[j];i++)cout<<0;
	print(pr[j],x|1);
}
void solve(){
	cin>>n>>m>>s;s=' '+s;
	if(ID>=4&&ID<=6){
		if(n*(n+1)/2-1>m)return cout<<"Impossible"<<'\n',void();
		for(int i=1;i<=2000;i++)w[i]=(i+max(1,i-n+2))*(i-max(1,i-n+2)+1)/2;//³¤Îª i µÄ 0 
		memset(f,0x3f,sizeof(f));
		f[0]=0;
		for(int i=1;i<=2000;i++){
			for(int j=w[i];j<=m;j++)
				if(f[j]>f[j-w[i]]+1+i)
					f[j]=f[j-w[i]]+1+i,pr[j]=j-w[i],t[j]=i;
//			if(w[i]<=m){
//				for(int j=0;j<=m;j++)
//					cout<<f[j]<<' ';
//				cout<<endl;
//			}
		}
//		cout<<f[m]<<'\n';
		if(f[m]>inf/2)return cout<<"Impossible"<<'\n',void();
		print(m,0);cout<<'\n';
		return;
	}
	fl=0;
	for(k=n;k<=15;k++){
		for(int i=1;i+n-1<=k;i++){
			l=i,r=i+n-1,dfs(1);
			if(fl)break;
		}
		if(fl)break;
	}
	if(!fl)cout<<"Impossible"<<'\n';
}
bool ED;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	cerr<<(&ED-&ST)/1024.0/1024<<endl;
	cin>>ID>>T;while(T--)solve();
	return 0;
}
/*
0 20
5 1
00000
5 2
00000
5 3
00000
5 4
00000
5 5
00000
5 6
00000
5 7
00000
5 8
00000
5 9
00000
5 10
00000
5 11
00000
5 12
00000
5 13
00000
5 14
00000
5 15
00000
5 16
00000
5 17
00000
5 18
00000
5 19
00000
5 20
00000

0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/
