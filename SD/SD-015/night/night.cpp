#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define N 255
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x;
}
int c,T,n,m;
int a[N],b[N];

namespace Sub1{
int a2[N];
int flag;
void dfs(int l,int r,int s){
	if(flag) return;
	if(r-l+1==m){
		flag=1;
		for(int i=1;i<=m;i++) if(a2[l+i-1]!=b[i]) flag=0;
		if(flag){
			puts("Yes");
			for(int i=n-m-1;i>=0;i--) cout<<(s>>i&1)+1<<" ";
			cout<<"\n";
		}
		return;
	}
	int pre=a2[r+1];
	a2[r+1]=a2[l]^a2[l+1];
	dfs(l+2,r+1,s*2);
	a2[r+1]=pre;
	if(flag) return;
	pre=a2[l-1];
	a2[l-1]=a2[r-1]^a2[r];
	dfs(l-1,r-2,s*2+1);
	a2[l-1]=pre;
}
void solve(){
	for(int i=1;i<=n;i++) a2[i+n]=a[i];
	flag=0;
	dfs(n+1,n+n,0);
	if(!flag) puts("No");
}

}

namespace Sub2{
	
void solve(){
	int sum=0;
	for(int i=1;i<=n;i++) sum^=a[i];
	if(b[1]==sum){
		puts("Yes");
		for(int i=1;i<n;i++) cout<<"1 ";
		cout<<"\n";
	}else puts("No");
}
}

namespace Sub3{

int sum[N];
bool check(int l,int r){
	int val1=sum[r]^sum[l-1],val2=sum[n]^val1;
	int len1=0,len2=0;
	if((l-1)%2==0) len1=r-l+1,len2=n-r+(l-1)/2;
	else if((n-r)%2==0) len1=l-1+(n-r)/2,len2=r-l+1,swap(val1,val2);
	else if(n-r>1) len1=r-l+1,len2=n-r-1;
	else if(l-1>1) len1=l-1-1,len2=r-l+1,swap(val1,val2);
	else return 0;
	if(len1%3==0||len2%3==0) return 0; 
	len1%=3,len2%=3;
	if(len1!=len2) swap(val1,val2);
	if(b[1]==val1&&b[2]==val2) return 1;;
	return 0;
}
void construct(int l,int r){
	int val1=sum[r]^sum[l-1],val2=sum[n]^val1;
	int len1=0,len2=0;
	vector<int> ans;
	if((l-1)%2==0) {
		len1=r-l+1,len2=n-r+(l-1)/2;
		for(int i=1;i<=(l-1)/2;i++) ans.push_back(1);
	}
	else if((n-r)%2==0) {
		len1=l-1+(n-r)/2,len2=r-l+1,swap(val1,val2);
		for(int i=1;i<=(n-r)/2;i++) ans.push_back(2);
	}
	else if(n-r>1) {
		len1=r-l+1,len2=n-r-1;
		ans.push_back(2),ans.push_back(1);
	}
	else if(l-1>1) {
		len1=l-1-1,len2=r-l+1,swap(val1,val2);
		ans.push_back(1),ans.push_back(2);
	}
	while(len1>=3){
		ans.push_back(1),ans.push_back(1),ans.push_back(2);
		len1-=3;
	}
	while(len2>=3){
		ans.push_back(2),ans.push_back(2),ans.push_back(1);
		len2-=3;
	}
	if(len1==2){
		ans.push_back(1);
		if(len2==2) ans.push_back(1);
	}else if(len2==2) ans.push_back(2);
	for(int x:ans) cout<<x<<" ";
	cout<<"\n";
}

void solve(){
	for(int i=1;i<=n;i++) sum[i]=sum[i-1]^a[i];
	int flag=0;
	for(int l=1;l<=n;l++){
		for(int r=l;r<=n;r++){
			if(!flag&&check(l,r)) {
				puts("Yes");
				construct(l,r);
				flag=1;
			}
		}
	}
	if(!flag) puts("No");
}

}

namespace Sub4{

int dp[N][N],sum[N];
int st[N],top;

void solve(){
	for(int i=1;i<=n;i++) sum[i]=sum[i-1]^a[i];
	memset(dp,0,sizeof(dp));
	dp[2][2]=1;
	for(int i=2;i<n;i++){
		for(int j=2;j<m;j++){
			if(!dp[i][j]) continue;
			for(int k=1;i+k<=n;k+=3){
				if(!dp[i+k][j+1]&&(sum[i+k]^sum[i])==b[j+1]&&(k>1||i==j)) dp[i+k][j+1]=k;
			}
		}
	}
	if(!dp[n][m]) {
		puts("No");
		return;
	}
	vector<int> ans;
	int cnt=0;
	for(int j=m,i=n;j>=3;j--){
		if(dp[i][j]==1) break;
		for(int l=dp[i][j];l>4;l-=3){
			ans.push_back(2);
			ans.push_back(2);
			ans.push_back(1);
		}
		ans.push_back(2);
		ans.push_back(2); 
		cnt++;
		i-=dp[i][j];
	}
	while(cnt--) ans.push_back(1);
	puts("Yes");
	for(int x:ans) cout<<x<<" ";
	cout<<"\n";
}

}


int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	read(c),read(T);
	while(T--){
		read(n),read(m);
		for(int i=1;i<=n;i++) read(a[i]);
		for(int i=1;i<=m;i++) read(b[i]);
		if(c>=1&&c<=2){
			Sub1::solve();
			continue;
		}
		if(c==3){
			Sub2::solve();
			continue;
		}
		if(c>=4&&c<=6){
			Sub3::solve();
			continue;
		}
		if(c>=7&&c<=11){
			Sub4::solve();
			continue; 
		}
		
	}
	return 0;
}

/*


g++ checker.cpp -o checker -std=gnu++14 -O2 -static

checker night4.in night.out

 


*/
