#include<bits/stdc++.h>
#define pii pair<int,int>
#define fi first
#define se second
#define MP make_pair
#define ep emplace
#define eb emplace_back
#define ALL(x) x.begin(),x.end();
#define SZ(x) (int)x.size()
#define rep(i,j,k) for(int i=j;i<=k;i++)
#define per(i,j,k) for(int i=j;i>=k;i--)
typedef long long ll;
using namespace std;
bool Mbe;

int read(){
	int s=0;
	char c=getchar();
	while(c<'0'||c>'9')c=getchar();
	while(c>='0'&&c<='9')s=s*10+c-'0',c=getchar();
	return s;
}

const int N=205,M=3005;
bitset<M>f[M][N][2];
int n,m,a[N],nxt[N],tr[N][2],chk[N][N];
pii sum[N][N],sum2[N][2];
char str[N];
vector<pair<int,pii>>trans[N];
int ans[M];
int work(int len){
	int res=0,flag=0;
	rep(i,1,len){
		rep(j,1,len-i+1){
			if(ans[i+j-1]<a[j]){
				res+=len-i+1-j+1;
				break;
			}
			if(ans[i+j-1]>a[j])break;
			if(j==n){
				flag=1;
				break;
			}
			res++;
		}
	}
	assert(flag);
	return res;
}
mt19937 rnd(time(0));

bool Med;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	freopen("string7.in","r",stdin);
//	freopen("my.out","w",stdout);
//	fprintf(stderr,"%.3lfmb\n",(&Mbe-&Med)/1024./1024.);
	read();
	for(int T=read();T--;){
//		n=rnd()%50+1,m=rnd()%300+1;
//		rep(i,1,n)str[i]=rnd()%2+'0';
		n=read(),m=read();
		scanf("%s",str+1);
		rep(i,1,n)a[i]=str[i]-'0';
		for(int i=2,j=0;i<=n;i++){
			while(j&&a[i]!=a[j+1])j=nxt[j];
			nxt[i]=j+=(a[i]==a[j+1]);
		}
		rep(l,1,n)rep(r,l,n){
			chk[l][r]=0;
			rep(i,1,r-l+1){
				if(a[l+i-1]!=a[i]){
					if(a[l+i-1]<a[i])chk[l][r]=1;
					else chk[l][r]=-1;
					break;
				}
			}
//			printf("chk[%d][%d]=%d\n",l,r,chk[l][r]);
		}
		rep(i,0,n)rep(c,0,1){
			int j=i;
			while(j&&(j==n||a[j+1]!=c))j=nxt[j];
			tr[i][c]=j+=(a[j+1]==c);
//			printf("tr[%d][%d]=%d\n",i,c,tr[i][c]);
		}
		rep(i,1,n)rep(j,i,n){
			sum[i][j]=sum[i-1][j];
			rep(k,i,j){
				if(chk[i][k]==1)sum[i][j].se++;
				else if(chk[i][k]==0&&(i>1||k<n))sum[i][j].se++;
			}
//			printf("sum[%d][%d]=%d\n",i,j,sum[i][j].se);
		}
		rep(i,0,n)rep(c,0,1)trans[i].clear();
		rep(i,0,n)rep(c,0,1){
			int j=tr[i][c];
			pii val;
			if(!j){
				val=sum[i][i];
				if(c<a[1])val.fi++;
				else if(c==a[1]&&n>1)val.se++;
			}else{
				val=sum[i-j+1][i];
			}
			rep(k,1,min(i,i-j+1)){
				if(chk[k][i]==1)val.fi++;
				else if(chk[k][i]==0&&(k>1||i<n)&&(c<a[i-k+2]))val.fi++;
			}
			if(i!=j||val.fi||val.se)trans[j].eb(MP(i,val));
			sum2[i][c]=val;
//			printf("sum2[%d][%d]=%d %d\n",i,c,val.fi,val.se);
		}
		rep(i,0,n)rep(j,0,1)f[0][i][j].reset();
		rep(i,0,n)if(m>=sum[i][i].se){
			f[0][i][i==n][m-sum[i][i].se]=1;
		}
		int pos=-1,st=0,tp=1,now=0;
		rep(t,0,M-2){
			rep(i,0,n)rep(o,0,1)f[t+1][i][o].reset();
			if(f[t][0][1][0]){
				pos=t;
				break;
			}
			bool flag=0;
			rep(i,0,n)rep(o,0,1)if(f[t][i][o].any()){
				flag=1;
				for(auto&it:trans[i]){
					int j=it.fi,cnt=it.se.fi*(t+1)+it.se.se;
					f[t+1][j][o|(j==n)]|=f[t][i][o]>>cnt;
				}
			}
			if(!flag)break;
		}
		if(!~pos)printf("Impossible\n");
		else{
			per(i,pos,1){
				rep(c,0,1){
	//				putchar(c+'0');
					int val=now+sum2[st][c].fi*i+sum2[st][c].se;
					if(st==n&&tp&&val<=m&&f[i-1][tr[st][c]][0][val])tp=0;
					if(f[i-1][tr[st][c]][tp][val]){
						st=tr[st][c];
						now=val;
						putchar(c+'0');
						ans[pos-i+1]=c;
						break;
					}
				}
			}
			putchar('\n');
//			cerr<<work(pos)<<" "<<m<<endl;
//			if(work(pos)!=m){
//				cout<<n<<" "<<m<<endl;
//				rep(i,1,n)cout<<a[i];
//				exit(0);
//			}
//			assert(work(pos)==m);
		}
	}
	return 0;
}
/*
0 1
46 964
0000000000000000000000000000000000000000000000
*/
