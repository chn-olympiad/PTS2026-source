#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;
typedef unsigned ui;
#define gc getchar()
#define pc(x) putchar(x)
inline int rd(){int x=0;char c=gc;while(c<48||c>57) c=gc;while(c>47&&c<58) x=(x<<3)+(x<<1)+(c^48),c=gc;return x;}
inline string rds(){string s="";char c=gc;while(c<48||c>57) c=gc;while(c>47&&c<58) s+=c,c=gc;return s;}
inline void ot(int x){if(x>9) ot(x/10),pc((x%10)^48);else pc(x^48);}
inline void ots(string s){for(int i=0;i<s.length();++i) pc(s[i]);}
int c,t,n,k,dp[2009],dp2[2009],w[2009],g[2009],g2[2009],dp3[2009][20009],dp4[2009][20009],g3[2009][20009],g4[2009][20009];
string s;
set<int> a;
bool check(string t){
	bool flag=0;
	for(int i=0;i+s.length()<=t.length();++i) if(t.substr(i,s.length())==s){flag=1;break;}
	if(!flag) return 0;
	int o=0;
	for(int i=0;i<t.length();++i) for(int j=i;j<t.length();++j) if(s>t.substr(i,j-i+1)) ++o;
	return o==k;
}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	c=rd(),t=rd();
	while(t--){
		n=rd(),k=rd(),s=rds();
		if(c>=1&&c<=3){
			bool flag=0;
			for(int i=1;i<=15;++i){
				for(int j=0;j<(1<<i);++j){
					string e="";
					for(int k=0;k<i;++k) e+=((j&(1<<k))?'1':'0');
					if(check(e)){ots(e),pc('\n');flag=1;break;}
				}
				if(flag) break;
			}
			if(!flag) ots("Impossible\n");
			continue;
		}
		else if(c>=4&&c<=6){
			if(n==1){ots("Impossible\n");continue;}
			memset(dp,0x3f,sizeof(dp)),memset(dp2,0x3f,sizeof(dp2));
			dp[0]=-1;
			for(int i=1;i<n;++i) w[i]=i*(i+1)/2;
			for(int i=n;i<=k;++i) w[i]=(n-1)*i-(n-2)*(n-1)/2;
			for(int i=1;i<=k;++i) for(int j=1;j<=k&&w[j]<=i;++j) if(dp[i]>=dp[i-w[j]]+j+1) dp[i]=dp[i-w[j]]+j+1,g[i]=j;
			for(int i=1;i<=k;++i) for(int j=1;j<=k&&w[j]<=i;++j){
				if(j>=n&&dp2[i]>=dp[i-w[j]]+j+1) dp2[i]=dp[i-w[j]]+j+1,g2[i]=-j;
				if(dp2[i]>=dp2[i-w[j]]+j+1) dp2[i]=dp2[i-w[j]]+j+1,g2[i]=j;
			}
			if(dp2[k]>10000000){ots("Impossible\n");continue;}
			string r="";
			while(g2[k]>=0){for(int i=0;i<g2[k];++i) r+='0';r+='1';k-=w[g2[k]];}
			for(int i=0;i<-g2[k];++i) r+='0';r+='1';k-=w[-g2[k]];
			while(k){for(int i=0;i<g[k];++i) r+='0';r+='1';k-=w[g[k]];}
			r=r.substr(0,r.length()-1);
			ots(r);pc('\n');
			continue;
		}
		else if(c>=7&&c<=9){
			bool flag=0;
			if(n==1){
				int l=1,r=0,o;
				while(r<k) ++l,r+=l;
				o=l;
				while(r>k) --r,--o;
				string t="";
				for(int i=1;i<=l;++i) t+=(i==o?'1':'0');
				ots(t),pc('\n');
				continue;
			}
			else{
				for(int S=n;S<=k;++S) if(S*(S+1)/2>k){
					int T=S*(S+1)/2-k;
					if((S-n+1)*(S-n+2)/2<T) continue;
					memset(dp3,0,sizeof(dp3)),memset(dp4,0,sizeof(dp4));
					dp3[0][0]=1,dp4[0][0]=1,g4[0][0]=0;
					for(int i=1;i<=S-n+1;++i){
						for(int j=i;j<=T;++j){
							if(j==i) dp3[i][j]=1,g3[i][j]=0;
							else if(dp3[i-1][j-i]) dp3[i][j]=1,g3[i][j]=i-1;
							else if(i>=n+1&&dp4[i-n-1][j-i]) dp3[i][j]=1,g3[i][j]=g4[i-n-1][j-i];
						}
						for(int j=0;j<=T;++j){
							if(dp4[i-1][j]) dp4[i][j]=1,g4[i][j]=g4[i-1][j];
							else if(dp3[i][j]) dp4[i][j]=1,g4[i][j]=i;
						}
					}
					if(!dp4[S-n+1][T]) continue;
					int u=g4[S-n+1][T],v=T;
					a.clear();
					while(v){
						a.insert(u);
						v-=u,u=g3[u][u+v];
					}
					flag=1;
					string t="";
					for(int i=S;i;--i) if(a.lower_bound(i-n+1)==a.end()||*a.lower_bound(i-n+1)>i) t+='0';else t+='1';
					ots(t),pc('\n');
					break;
				}
			}
			if(!flag) ots("Impossible\n");
			continue;
		}
	}
	return 0;
}