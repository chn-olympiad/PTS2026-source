#include<bits/stdc++.h>
#define int long long
#define ll long long
#define pii pair<int,int>
#define fr first
#define sc second
#define gtc getchar
#define ptc putchar
#define root 1,1,n
#define lsrt rt<<1
#define rsrt rt<<1|1
using namespace std;
ll read(){
	ll x=0,f=1;char ch=gtc();
	while(ch<'0'||ch>'9') {if(ch=='-') f=-1; ch=gtc();}
	while(ch>='0'&&ch<='9'){x=x*10+ch-'0',ch=gtc();}
	return x*f;
}
void write(ll x){
	if(x<0) ptc('-'),x=-x;
	if(x>=10) write(x/10);
	ptc(x%10+'0');
}
inline void println(ll x){ write(x),ptc('\n'); }
inline void printsp(ll x){ write(x),ptc(' ');}
const int maxn=205,maxk=3005,inf=1e18;
int Test,n,k,now,rk[maxn],ans[maxn],flag=0;
int dp[maxk],pre[maxk],txt[maxk];
char s[maxn];

bool check(){
	int hav=0,num=0;
	for(int i=1;i<=now;i++){
		int jd=1,pos=-1,bktime=min(now,i+n-1);
		if(i+n-1>now) bktime++;
		for(int j=i;j<=min(now,i+n-1);j++){
			if(jd==1&&rk[j]!=s[j-i+1]-'0'){
				jd=0;
				bktime=j;
				if(rk[j]<s[j-i+1]-'0') pos=j;
			}	
		}
		if(jd&&(i+n-1<=now)) hav=1;
		num+=(bktime-i); 
		if(pos!=-1) num+=(now-pos+1);
//		cout<<i<<" ~ "<<pos<<" "<<bktime<<"\n"; 
//		if(now==2&&rk[1]==1&&rk[2]==1){
//			cout<<i<<" ~ "<<pos<<" pospos\n";
//		}
	}
//	cout<<"hav and num "<<hav<<" "<<num<<"\n";
	if(hav&&num==k) return 1;
	return 0;
}
void dfs(int dep){
	if(flag) return ;
	if(dep==now+1){
		if(check()){
			flag=1;
			for(int i=1;i<=now;i++)
				ans[i]=rk[i];
//			cout<<now<<" "<<rk[1]<<" "<<rk[2]<<" update\n";
		}
		return ;
	}
	rk[dep]=0,dfs(dep+1);
	rk[dep]=1,dfs(dep+1);
}
void solve(){
	n=read(),k=read();
	cin>>(s+1);
	if(Test>=4&&Test<=6){
		for(int i=0;i<=k+10;i++)
			dp[i]=inf,pre[i]=txt[i]=0; 
		dp[0]=0;
		for(int i=1; ;i++){
			int sum=0;
			for(int j=1;j<=min(i,n-1);j++)
				sum+=i-j+1; 
			if(sum>k){
//				cout<<i<<" breaktime\n";
				break;
			}
//			cout<<i<<" "<<sum<<" isum\n";
			txt[i]=sum;
			for(int j=k;j>=sum;j--){
				if(dp[j-sum]==inf) continue;
				if(dp[j-sum]+1<=dp[j]){
					dp[j]=dp[j-sum]+1;
					pre[j]=i;
				}
			}
		}
		if(dp[k]==inf||pre[k]<n){
			puts("Impossible");
		}else{
//			cout<<txt[334]<<" "<<txt[4]<<" "<<txt[1]<<" isit correct??\n";
			int x=k;
			while(x){
				for(int tt=1;tt<=pre[x];tt++)
					ptc('0');
//				cout<<x<<" "<<dp[x]<<" "<<pre[x]<<" "<<txt[pre[x]]<<"\n";
				if(x-txt[pre[x]]) ptc('1');
				x-=txt[pre[x]];
			}
			ptc('\n');
		}
		return ;
	}
	if(Test<=3){
		for(now=n; now<=15 ;now++){
			flag=0;
			dfs(1);
			if(flag){
				for(int i=1;i<=now;i++)
					ptc(ans[i]+'0');
				ptc('\n');
				return ;
			}
		}
		puts("Impossible");
//		cout<<check()<<" chk\n"; 
		return ;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	Test=read();
	int T=read();
	while(T--) solve();
	return 0;
}
/*
4 1
46 964
0000000000000000000000000000000000000000000000
*/
