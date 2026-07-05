#include<bits/stdc++.h>
using namespace std;
int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch<48||ch>57){
		if(ch=='-'){
			f=-f;
		}
		ch=getchar();
	}
	while(ch>=48&&ch<=57){
		x=x*10+ch-48;
		ch=getchar();
	}
	return x*f;
}
long long qsm(long long a,int b){
	long long c(1);
	while(b){
		if(b&1){
			c=c*a%998244353;
		}
		a=a*a%998244353;
		b=b>>1;
	}
	return c;
}
vector<int>ct[5001];
long long dp[5001][5001];
long long gl[5001];
long long zc[5001];
long long zc2[5001];
bool bj[5001];
int si[5001];
int si2[5001];
int zs[5001];
long long da;
long long jc[5001];
long long ly[5001];
long long ly2[5001];
void dfs1(const int w,const int f){
	zs[w]=1;
	si2[w]=1;
	si[w]=0;
	if(ct[w].size()==1&&w>1){
		dp[w][1]=1;
		return;
	}
	for(int v:ct[w]){
		if(v!=f){
			dfs1(v,w);
			zs[w]=max(zs[w],zs[v]+1);
			si[w]=si[w]+zs[v];
			si2[w]=si2[w]+si2[v];
		}
	}
	for(int v=0;v<=zs[w];++v){
		dp[w][v]=0;
	}
	gl[0]=1;
	int a(0);
	for(int v=1;v<=si[w];++v){
		gl[v]=0;
	}
	for(int v:ct[w]){
		if(v==f)continue;
		for(int var=0;var<=a+zs[v];++var){
			zc2[var]=0;
		}
		for(int var=0;var<=a;++var){
			for(int va=1;va<=zs[v];++va){
				zc2[var+va]=(zc2[var+va]+gl[var]*dp[v][va])%998244353;
			}
		}
		a=a+zs[v];
		for(int var=0;var<=a;++var){
			gl[var]=zc2[var];
		}
	}
	if(ct[w].size()==1||ct[w].size()==2&&w>1){
		long long b,c;
		for(int v:ct[w]){
			if(v==f)continue;
			for(int var=1;var<=zs[v];++var){
				dp[w][var]=dp[v][var];
			}
		}
		for(int var=zs[w];var;--var){
			dp[w][var]=dp[w][var-1];
		}
		return;
	}
	long long b,c;
	for(int v:ct[w]){
		if(v==f)continue;
		bj[0]=0;
		zc[0]=0;
		for(int va=0;va<=zs[v];++va){
			if(dp[v][va]){
				c=qsm(dp[v][va],998244351);
				break;
			}
		}
		for(int var=1;var<=a;++var){
			bj[var]=0;
			zc[var]=0;
			b=gl[var];
			for(int va=min(zs[v],var);va;--va){
				if(dp[v][va]){
					if(bj[var-va]){
						b=(b-zc[var-va]*dp[v][va])%998244353;
					}
					else{
						bj[var-va]=1;
						zc[var-va]=b*c%998244353;
						break;
					}
				}
			}
		}
		for(int var=1;var<=zs[v];++var){
			for(int va=0;va<=a-zs[v];++va){
				b=dp[v][var]*zc[va]%998244353*ly2[va+var]%998244353;
				dp[w][var]=(dp[w][var]+b*var)%998244353;
				da=(da+b*va%998244353*si2[v])%998244353;
			}
		}
	}
	for(int var=zs[w];var;--var){
		dp[w][var]=dp[w][var-1];
	}
	return;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int a,b,c,d,e;
	a=read();
	b=read();
	jc[0]=1;
	for(int v=1;v<=5000;++v){
		jc[v]=jc[v-1]*v%998244353;
	}
	ly[5000]=qsm(jc[5000],998244351);
	for(int v=5000;v;--v){
		ly[v-1]=ly[v]*v%998244353;
	}
	for(int v=5000;v;--v){
		ly2[v]=ly[v]*jc[v-1]%998244353;
	}
	ly2[0]=1;
	while(b--){
		c=read();
		if(c==1){
			puts("0");
			continue;
		}
		for(int v=1;v<=c;++v){
			ct[v].clear();
		}
		for(int v=1;v<c;++v){
			d=read();
			e=read();
			ct[d].push_back(e);
			ct[e].push_back(d);
		}
		da=0;
		dfs1(1,0);
		cout<<(da+998244353)%998244353<<'\n';
	}
	return 0;
} 