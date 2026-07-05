#include<bits/stdc++.h>

using namespace std;

int n,k,fg;string s;
inline int calc(string s,string t){
	int n=t.size(),m=s.size(),res=0;fg=0;
	for(int i=0;i<n;++i){
		for(int j=0;j<n-i;++j){
			if(t[i+j]>s[j]) break;
			if(t[i+j]<s[j]){res+=(n-i-j);break;}
//			cout << i << ' ' << j << ' ' << res << ' ' << fg <<  ' ' << m << '\n';
			if(j==m-1){fg=1;break;}
			++res;
		}
	}
	return res;
}
void work(){
	cin>>n>>k>>s;string ans;ans.clear(); 
	for(int i=0;i<(1<<15);++i){
		string tmp;tmp.clear();
		for(int j=0;j<15;++j){
			tmp+=((i>>j)&1)+'0';
			int now=calc(s,tmp);
			if(now>k) break;
			if(now==k&&fg){
				if(ans.empty()||ans.size()>tmp.size()) ans=tmp;
				break;
			}
		}
	}
	if(ans.empty()) cout << "Impossible\n";
	else cout << ans << '\n';
}
int dp[2010],op[2010],pre[2010];string ans;
inline void Zero(int ops=0){
	if(!ops) cin>>n>>k>>s;
	if(k<n*(n+1)/2-1){cout << "Impossible\n";return ;}
	k-=n*(n+1)/2-1;ans.clear();memset(dp,127/3,sizeof(dp));memset(op,0,sizeof(op));dp[0]=0;
	for(int i=1;i<=k/(n-1);++i) dp[i*(n-1)]=i,op[i*(n-1)]=1;
	for(int i=1;i<n;++i){
		int sum=i*(i+1)/2;
		for(int j=sum;j<=k;++j){
			int c=dp[j-sum]+i+1;
			if(c<dp[j]){dp[j]=c;pre[j]=i;op[j]=0;}
		}
	}
	if(dp[k]<=1000000){
		int tmp=dp[k];
		while(k){
			if(op[k]==1){
				ans='0'+ans;
				k-=n-1;
			}else {
				int p=pre[k];ans+='1';
				for(int i=1;i<=p;++i) ans+='0';
				k-=p*(p+1)/2;
			}
		}
		if((int)ans.size()!=tmp) exit(-1);
		for(int i=1;i<=n;++i) ans='0'+ans;
		cout << ans << '\n';
	}else cout << "Impossible\n";
}
string Z[10010],O[10010];
inline void One(){
	cin>>n>>k>>s;
	int x=5e8,y=5e8,z=5e8;
	for(int i=0;;++i){
		if((i+n)*(i+n+1)/2-1>k) break;
		int res=(i+n)*(i+n+1)/2-1;
		for(int j=0;j<=1000;++j){//中间 1 的个数 
			if(res+j*(n-1)+i*j>k) break;
			int res2=res+j*(n-1)+i*j;
			for(int c=0;;++c){
//				if(i>1000) exit(114);
//				if(j>1000) exit(514);
//				if(c>1000) exit(154);
				int res3=res2+c*(c+1)/2+c*i+c*(n-1);
				if(res3>k) break;
				if(res3==k){
					if(x+y+z>i+j+c){
						x=i;y=j;z=c; 
					}
					break;
				}
			}
		}
	}
	if(x<=100000000){
		string tmp=Z[x]+s+O[y]+Z[z];
		cout << tmp << '\n';
	}else cout << "Impossible\n";
}
inline void zone(){
	cin>>n>>k>>s;
	int x=5e8,y=5e8,z=5e8,qaq=0;
	for(char x:s) qaq|=x=='1';
	if(!qaq) return Zero(1);
	for(int i=0;;++i){
		if(i*(i+1)/2+i*n>k) break;
		int res=i*(i+1)/2+i*n;
		for(int j=0;j<=1000;++j){//中间 1 的个数 
			if(res+i*j>k) break;
			for(int c=0;;++c){
				string tmp=Z[i]+s+O[j]+Z[c];
				int res3=calc(s,tmp);
				if(res3>k) break;
				if(res3==k){
					if(x+y+z>i+j+c){
						x=i;y=j;z=c; 
					}
					break;
				}
			}
		}
	}
	if(x<=100000000){
		string tmp=Z[x]+s+O[y]+Z[z];
		cout << tmp << '\n';
	}else cout << "Impossible\n";
}

int main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	for(int i=1;i<=1000;++i) Z[i]=Z[i-1]+'0';
	for(int i=1;i<=1000;++i) O[i]=O[i-1]+'1';
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int cas,T;cin>>cas>>T;
	if(cas<=3) while(T--) work();
	else if(cas<=6) while(T--) Zero();
	else if(cas<=9) while(T--) One();
	else while(T--) zone();
	return 0;
}
/*
	感觉最优化非常困难，贪心。
	A 性质直接枚举，B 性质直接 DP，C 猜个结论直接枚举。
	先写个枚举看看水平。 
	获得了 45 分。 
*/