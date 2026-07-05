#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define fi first
#define se second
#define debug(...) fprintf(stderr,__VA_ARGS__)
#define mems(arr,x) memset(arr,x,sizeof(arr))
#define memc(arr1,arr2) memcpy(arr1,arr2,sizeof(arr2))
using namespace std;
bool mem1;
inline void gmn(int &x,int y){(x>y)&&(x=y);}
inline void gmx(int &x,int y){(x<y)&&(x=y);}
int C;
namespace OIMATT{
	const int maxn=2010;
	int n,m,k;
	int a[maxn],b[maxn];
	namespace all0{
		int f[maxn][maxn],fr[maxn][maxn],w[maxn];
		bool check(){for(int i=1;i<=n;i++)if(a[i])return false;return true;}
		inline int calc(int x){int res=0;for(int i=1;i<=x;i++)res+=min(i+n-2,x)-i+1;return res;}
		void solve(){
			if(n*(n-1)/2-1>k)	return puts("Impossible"),void();
			int lim=0;while(calc(lim+1)<=k)lim++;
			for(int i=1;i<=lim;i++)	w[i]=calc(i);
			mems(f,0x3f);
			for(int i=n;i<=lim;i++)	fr[1][w[i]]=f[1][w[i]]=i;
			int ans=1e9,x;
			for(int i=1;i<=k;i++){
				if(i+i-1>ans)	break;
				for(int j=1;j<=lim;j++)for(int p=w[j];p<=k;p++){
					if(f[i][p]>f[i-1][p-w[j]]+j+1){
						f[i][p]=f[i-1][p-w[j]]+j+1;
						fr[i][p]=j;
					}
				}
				if(ans>f[i][k])	x=i,ans=f[i][k];
			}
			int y=k;
			string out="";
			while(x){
				for(int i=1;i<=fr[x][y];i++)	out+='0';
				if(x^1)	out+='1';
				y-=w[fr[x][y]];x--;
			}
			reverse(out.begin(),out.end());
			for(char i:out)	putchar(i);putchar('\n');
		}
	}
	namespace baoli{
		int dq[maxn];
		inline int calc(int len){
			int res=0;
			for(int i=1;i<=len;i++){
				int now=0;
				bool flag=false;
				for(int j=1;j<=n&&i+j-1<=len;j++){
					if(flag)	now++;
					else if(dq[i+j-1]<a[j]){flag=true;now++;}
					else if(dq[i+j-1]>a[j])break;
					else if(j^n)now++;
				}
				if(flag)	now=len-i+1;
				res+=now;
				if(res>k)	return res;
			}
			return res;
		}
		bool dfs(int x,int y){
			int cc=calc(x-1);
			if(cc>k)	return false;
			if(x>y){
				if(cc!=k)	return false;
				for(int i=1;i+n-1<=y;i++){
					bool flag=true;
					for(int j=1;j<=n;j++)if(dq[i+j-1]^a[j]){flag=false;break;}
					if(flag){
						for(int i=1;i<=y;i++)printf("%d",dq[i]);puts("");
						return true;
					}
				}
				return false;
			}
			dq[x]=0;if(dfs(x+1,y))return true;
			dq[x]=1;if(dfs(x+1,y))return true;
			return false;
		}
		void solve(){
			for(int i=n;i<=15;i++)if(dfs(1,i))return;
			puts("Impossible");
		}
	}
    void matt(int _cases){
    	mems(a,0);mems(b,0);
    	m=0;
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++)	scanf("%1d",&a[i]);
        if(C>=1&&C<=3)	return baoli::solve();
        if(n==1&&!a[1])	return puts("Impossible"),void();
        if(all0::check())	return all0::solve();
    }
}
bool mem2;
int main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	double sta=clock();
	debug("%.2fMB\n",abs(&mem1-&mem2)/1024./1024);
	int T=1;scanf("%d%d",&C,&T);for(int i=1;i<=T;i++)OIMATT::matt(i);
	debug("%.0fms\n",(clock()-sta)/CLOCKS_PER_SEC*1000);
}