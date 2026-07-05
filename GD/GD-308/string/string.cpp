#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
using namespace std;
const int BUF=1<<20;
char buf[BUF],*p1=buf,*p2=buf;
inline char gc(){
	if(p1==p2)
		p2=(p1=buf)+fread(buf,1,BUF,stdin);
	return p1==p2?EOF:*p1++;
}
template<class T=int>
T read(T&&x=0){
	x=0;
	int fg=1;
	char c=gc();
	while(!isdigit(c)&&c!=EOF)
		fg-=(c=='-')<<1,c=gc();
	while(isdigit(c)&&c!=EOF)
		x=(x<<1)+(x<<3)+(c^48),c=gc();
	return x*=fg;
}
template<class T=string>
T reads(T&&x=""){
	x="";
	char c=gc();
	while((c==' '||c=='\n')&&c!=EOF)
		c=gc();
	while(c!=' '&&c!='\n'&&c!=EOF)
		x.push_back(c),c=gc();
	return x;
}
void solve1(){
	int n=read(),k=read();
	string s=reads();
	for(int i=s.size();i<=15;i++){
		for(int bse=0;bse<(1<<i)-1;bse++){
			string t;
			for(int k=0;k<i;k++)
				t.push_back('0'+((bse>>k)&1));
			if(t.find(s)>=t.size())continue;
			int cnt=0;
			for(int k=0;k<i;k++){
				for(int l=k+1;l<=i;l++){
					cnt+=bool(t.substr(k,l-k)<s);
				}
			}
			if(cnt==k){
				cout<<t<<endl;
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
int f[5005],pre[5005],ct[5005];
void solve2(){
	int n=read(),k=read();
	string s=reads();
	if(k<n*(n+1)/2-1)cout<<"Impossible\n";
	else{
		memset(f,0x3f,sizeof f);
		auto calc=[&](int x){
			if(x<n)return x*(x+1)/2;
			x-=n-1;
			return n*(n-1)/2+x*(n-1);
		};
		f[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=1;calc(j)<=i;j++){
				if(f[i]>f[i-calc(j)]+j+1){
					f[i]=f[i-calc(j)]+j+1;
					pre[i]=i-calc(j),ct[i]=j;
				}
			}
		}
		stack<int>stk;
		int u=k;
		while(u){
			stk.push(ct[u]);
			u=pre[u];
		}
		while(stk.size()){
			int u=stk.top();
			stk.pop();
			for(int i=1;i<=u;i++)
				cout<<0;
			if(stk.size())cout<<1;
		}
		cout<<endl;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),t=read();
	while(t--){
		if(c<=3)solve1();
		else if(c<=6)solve2();
		else cout<<"Impossible\n";
	}
}
