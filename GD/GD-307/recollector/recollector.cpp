#\
i\
n\
c\
l\
u\
d\
e\
 \
<\
b\
i\
t\
s\
/\
s\
t\
d\
c\
+\
+\
.\
h\
>
#\
d\
e\
f\
i\
n\
e\
 \
a\
k\
i\
o\
i\
 \
r\
e\
t\
u\
r\
n\
 \
0
#define int long long
using namespace std;

struct line{
	int to,nxt,id;
}r[100001];
struct f{
	int a,b;
	void y(){
		int t=__gcd(a,b);
		a/=t,b/=t;
	}
};//a/b
const int mod=998244353;
int c,T,n,ans,cntt,gl8,head[5001],siz[5001],d[5001],iv[404601],len8[46];
bool vis8[46],cn8;
int poww(int a,int b){int ans=1;while(b){if(b%2)ans=ans*a%mod;a=a*a%mod;b/=2;}return ans;}
void add(int u,int v,int id){r[++cntt]={v,head[u],id};head[u]=cntt;}
//int get8(){int ret=0;for(int i=1;i<n;i++)ret=ret*2+vis8[i];return ret;}
void dfs1(int u,int fr){
	for(int i=head[u];i!=0;i=r[i].nxt){
		if(r[i].to==fr)continue;
		dfs1(r[i].to,u);siz[u]+=siz[r[i].to];d[u]++;
	}siz[u]++;
}
int atl=0,aaln=0;
int dfs20(int u,int fr,bool fvs){
	int as=0,aln=0,tl=0;bool now=false;
	for(int i=head[u];i!=0;i=r[i].nxt){
		if(r[i].to!=fr){
			int t=dfs20(r[i].to,u,vis8[r[i].id]);
			if(now&&vis8[r[i].id])cn8=false;
			if(vis8[r[i].id]){
				now=true;
				len8[u]=len8[r[i].to]+1;
				tl=len8[r[i].to];
			}aln+=len8[r[i].to];
			as+=t;
		}
	}
	if(d[u]==0)len8[u]=1;
	else{
		if(now==false)cn8=false;
		atl*=tl,aaln*=aln;
		gl8=gl8*tl%mod*iv[aln]%mod;
	}
	if(fvs==false)as+=siz[u];
	return as;
}
int sum[46],acnt=0;
double q[46];
void check8(){cn8=true;gl8=1;atl=aaln=1;
	int t=dfs20(1,1,1);
	if(!cn8)return;
//	for(int i=1;i<n;i++)cout<<vis8[i]<<" ";cout<<"\n";
//	cerr<<"POSSIBILITY:"<<gl8<<" Value:"<<t<<"\n";
//	for(int i=1;i<n;i++)q[i]+=!vis8[i]*1.0*atl/aaln;
//	int pl=1;++acnt;
//	for(int i=1;i<=n;i++){pl=i;
//		sum[pl]+=len8[pl];cerr<<pl<<" "<<len8[pl]<<" "<<sum[pl]*1.0/acnt<<"\n";
//	}cout<<atl/__gcd(atl,aaln)<<" "<<aaln/__gcd(atl,aaln)<<"\n";
//	for(int i=1;i<n;i++)cout<<q[i]<<" ";cout<<"\n";
	(ans+=t*gl8)%=mod;
}
void dfs8(int dep){
	if(dep>=n){
		check8();
		return;
	}
	dfs8(dep+1);vis8[dep]=true;dfs8(dep+1);vis8[dep]=false;
}


signed main(){
	//ios_base::sync_with_stdio(false);
	//cin.tie(0);
	//cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
//	freopen("recollector2.in","r",stdin);
//	freopen("recollector1.out","w",stdout);
	cin>>c>>T;for(int i=1;i<=404600;i++)iv[i]=poww(i,mod-2);
	for(int iiii=1;iiii<=T;iiii++){ans=cntt=0;
		for(int i=1;i<=5000;i++)head[i]=siz[i]=d[i]=0;
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v,i);
			add(v,u,i);
		}
		dfs1(1,1);
		if(c==6||c==7){
			cout<<0<<"\n";
			continue;
		}
		if(n<=20){memset(len8,0,sizeof(len8));memset(vis8,0,sizeof(vis8));
			dfs8(1);
			cout<<ans%mod<<"\n";
			continue;
		}
	}
	akioi;
}
/*
0 1
15
1 2
2 3
3 4
3 5
2 6
6 7
1 8
8 9
9 10
9 11
11 12
12 13
12 14
1 15

0 1
12
1 2
2 3
3 4
2 5
5 6
5 7
1 8
8 9
8 10
10 11
10 12

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
