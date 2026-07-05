#include<bits/stdc++.h>
#define ll long long
#define ld long double
#define pii pair<int,int>
#define ve vector<int>
#define fi first
#define se second
#define pb push_back
#define mid ((l+r)>>1)
#define lx (x<<1)
#define rx (x<<1|1)
#define pcnt __builtin_popcount
using namespace std;
const int N=202,M=3250;
int T,n,k,b[N][2],c[N][2],d[N],p[N],g[M][N][2];
string s;
bitset<M>f[M][N][2];
void init(){
	d[1]=(n>1);
	for(int i=2,h=0;i<=n;i++){
		while(h&&s[i]!=s[h+1])h=p[h];
		if(s[i]==s[h+1])h++;
		p[i]=h,d[i]=d[h]+(i<n);
	}
	for(int i=0;i<=n;i++)
		for(int t=0;t<2;t++){
			int h=i,z=0;
			char ch=t+48;
			while(h)z+=(ch<s[h+1]),h=p[h];
			if(!h)z+=(ch<s[1]);
			h=i;
			while(h&&s[h+1]!=ch)h=p[h];
			if(s[h+1]==ch)h++;
			c[i][t]=h,b[i][t]=z;
		}
}
int chk(int m){
	f[0][0][0][0]=1;
	for(int i=1,x,y,zz;i<=m;i++){
		for(int j=0;j<=n;j++)
			f[i][j][0].reset(),f[i][j][1].reset(),
			g[i][j][0]=g[i][j][1]=0x01010101;
		for(int j=0;j<=n;j++)
			for(int z=0;z<2;z++)
				if(~g[i-1][j][z])
					for(int t=0;t<2;t++){
						x=c[j][t],y=d[x]+b[j][t]*(m-i+1),zz=z|(x==n);
						if(y+g[i-1][j][z]<=k)
							f[i][x][zz]|=f[i-1][j][z]<<y,
							g[i][x][zz]=min(g[i][x][zz],g[i-1][j][z]+y);
					}
	}
	int res=k+1;
	for(int j=0;j<=n;j++){
		if(f[m][j][1][k])return 1;
		res=min(res,g[m][j][1]);
	}
	if(res>k)return-1;
	return 0;
}
void cons(int m){
	int i=m,jj=0,zz=1,kk=k;
	for(;jj<=n;jj++)
		if(f[i][jj][zz][kk])break;
	string ans;
	while(i){
		for(int j=0,ff=1;j<=n&&ff;j++)
			for(int z=0;z<2&&ff;z++)
				for(int t=0,x,y;t<2&&ff;t++){
					x=c[j][t],y=d[x]+b[j][t]*(m-i+1);
					if(y<=kk&&x==jj&&zz==(z|(x==n))&&f[i-1][j][z][kk-y]){
						ans+=(char)(t+48);
						i--,jj=j,zz=z,kk-=y,ff=0;
					}
				}
	}
	reverse(ans.begin(),ans.end());
	cout<<ans<<'\n';
}
void slv(){
	cin>>n>>k>>s,s=" "+s+" ",init();
	memset(g[0],1,sizeof g[0]),g[0][0][0]=0;
	for(int i=n,x;i<=n+k+1;i++)
		if((x=chk(i))){
			if(x<0)cout<<"Impossible\n";
			else cons(i);
			return;
		}
	cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T,cin>>T;
	while(T--)slv();
	return 0;
}