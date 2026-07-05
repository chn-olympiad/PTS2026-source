#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2005;
int C,T,n,k,m,p[N],g[N][N],dp[N][N];
struct tr{
	int cnt,sum,p;
}a[N];
string s,t,ans;
int check(int x){
	int ans=0;
	if(x>=n){
		ans=(x-n+1)*(n-1);
		x=n-1;
	}
	return ans+x*(x+1)/2;
}
bool checker(int l,string t){
	++m;
	for(int i=1;i<=l;i++){
		int st=1;
		for(int j=i;j<=l;j++){
			if(a[st].p!=m)a[st].p=m,a[st].cnt=a[st].sum=0;
			st*=2;
			if(t[j]=='1')st++;
			if(a[st].p!=m)a[st].p=m,a[st].cnt=a[st].sum=0;
			a[st].cnt++;
			a[st].sum+=(l-j+1);
		}
	}
	int l2=s.size(),kk=0,p=0,st=1;
	for(int i=1;i<l2;i++){
		if(a[st].p!=m)a[st].p=m,a[st].cnt=a[st].sum=0;
		if(s[i]=='0')
			st*=2;
		else{
			if(a[st*2].p!=m)a[st*2].p=m,a[st*2].cnt=a[st*2].sum=0;
			kk+=a[st*2].sum;
			st=st*2+1;
		}
		if(a[st].p!=m)a[st].p=m,a[st].cnt=a[st].sum=0;
		if(i==l2-1){
			p=a[st].cnt;
		}else kk+=a[st].cnt; 
	}
	return (kk==k&&p);
}
int dfs(int x,string t){
	if(checker(x-1,t)){
		if(t.size()<ans.size())ans=t;
		return 1;
	}
	if(x>15)return 0;
	int k=0;
	t+='0';
	k|=dfs(x+1,t);
	t[x]='1';
	k|=dfs(x+1,t);
	return k;
}
void print(int x,int y,int op){
	if(!x&&y==k)return ;
	if(g[x][y]==1)print(x-1,y,op);
	else{
		print(x,y+p[x],0);
		for(int i=1;i<=x;i++)cout<<0;
		if(!op)cout<<1;
	}
	return ;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		ans="catcatcatcatcatcatcatcatcatcatcatcatcatcatcatcatcatcat";
		cin>>n>>k>>s;
		m=0;
		if(C>=4&&C<=6){
			int ans=1e18,d=0;
			for(int i=1;check(i)<=k;i++)p[++m]=check(i);
			if(check(n)>k)cout<<"Impossible\n";
			else{
				dp[0][k]=0;
				for(int i=0;i<k;i++)dp[0][i]=1e18; 
				for(int i=1;i<=m;i++){
					for(int j=k;j>=0;j--){
						dp[i][j]=dp[i-1][j];
						g[i][j]=1;
						if(j+p[i]<=k){
							if(dp[i][j+p[i]]+i+(j!=0)<=dp[i][j]){
								dp[i][j]=dp[i][j+p[i]]+i+(j!=0);
								g[i][j]=2;
							}
						}
					}
					if(dp[i][0]<ans)ans=dp[i][0],d=i;
				}
				print(d,0,1);
				cout<<"\n";
			}
		}else{
			s=" "+s;
			if(dfs(1," ")){
				int l=ans.size();
				for(int i=1;i<l;i++)cout<<ans[i];cout<<"\n";
			}
			else cout<<"Impossible\n";
		}
	}
} 