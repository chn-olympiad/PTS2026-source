#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define pii pair<int,int>
#define pb push_back
#define fi first
#define se second
using namespace std;
int Time=clock();
bool mst;
int c,T,n,K,s[25];
namespace sub1_3{
	int len,A[25];
	bool flag;
	void check(){
		int ans=0;
		for(int i=1;i<=len;i++)
			for(int j=i;j<=len;j++){
				if(j-i+1>n||A[j]>s[j-i+1])  break;
				else if(A[j]<s[j-i+1]){
					ans+=(len-j+1);
					break;
				}
				else if(j-i+1<n)  ans++;
			}
		if(ans==K){
			flag=1;
			for(int i=1;i<=len;i++)
				cout<<A[i];
			cout<<'\n';
		}
	}
	void dfs(int a,int b){
		if(flag)  return ;
		if(a==len+1){
			if(b)  check();
			return ;
		}
		if(!b){
			for(int i=a;i<=a+n-1;i++)
				A[i]=s[i-a+1];
			dfs(a+n,1);
		}
		if(b||(a+n-1<len)){
			A[a]=0;
			dfs(a+1,b);
			A[a]=1;
			dfs(a+1,b);
		}
	}
	void solve(){
		flag=0;
		for(int i=n;i<=15;i++){
			len=i;
			dfs(1,0);
			if(flag)  break;
		}
		if(!flag)  cout<<"Impossible\n";
	}
}
namespace sub4_5{
	int v[55],f[2005];
	string s1[55],s2[2005];
	void solve(){
		for(int i=1;i<n;i++){
			v[i]=i*(i+1)/2,s1[i].clear();
			for(int j=1;j<=i;j++)
				s1[i]=s1[i]+'0';
		}
		int INF=0x7fffffff;
		for(int i=1;i<=K;i++){
			f[i]=INF;
			for(int j=1;j<n;j++){
				if(i==v[j])  f[i]=j,s2[i]=s1[j];
				else if(i>=v[j]&&f[i-v[j]]!=INF&&f[i-v[j]]+j+1<f[i])  f[i]=f[i-v[j]]+1+j,s2[i]=s2[i-v[j]]+'1'+s1[j];
			}
		}
		if(K<v[n-1]+n-1){
			cout<<"Impossible\n";
			return ;
		}
		int ans=INF;
		string way;
		K-=v[n-1];
		for(int i=0;(n-1)*i<=K;i++){
			if((n-1)*i==K){
				ans=i+n-1;
				way.clear();
				for(int j=1;j<=ans;j++)
					way=way+'0';
			}
			else if(K>=f[K-(n-1)*i]&&f[K-(n-1)*i]!=INF&&f[K-(n-1)*i]+1+i+n-1<ans){
				ans=f[K-(n-1)*i]+1+i+n-1;
				way.clear();
				for(int j=1;j<=n-1+i;j++)
					way=way+'0';
				way=way+'1',way=way+s2[K-(n-1)*i];
			}
		}
		if(ans==INF)  cout<<"Impossible\n";
		else  cout<<way<<'\n';
	}
}
bool med;
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	string ss;
	while(T--){
		cin>>n>>K>>ss;
		ss=' '+ss;
		bool flag=1;
		for(int i=1;i<=n;i++){
			s[i]=(ss[i]=='1');
			if(s[i])  flag=0;
		}
		if(n<=15&&K<=200)  sub1_3::solve();
		else if(flag)  sub4_5::solve();
	}
	// cerr<<"Time:"<<fixed<<setprecision(5)<<1.0*(clock()-Time)/CLOCKS_PER_SEC<<"s\n";
	// cerr<<"Memory:"<<fixed<<setprecision(5)<<1.0*(&med-&mst)/1024.0/1024.0<<"MB\n";
	return 0;
}