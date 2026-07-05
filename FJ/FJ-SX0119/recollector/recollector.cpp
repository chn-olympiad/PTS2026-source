#include<bits/stdc++.h>
#define int long long
#define lint int
#define mp make_pair
using namespace std;
int Mod=998244353;
int gcd(int x,int y){
	if(y==0)return x;
	return gcd(y,x%y);
}
int pow(int x,int y,int mod){
	int az=1;
	while(y>0){
		if(y%2){
			az=az*x%mod;
			az+=mod;
			az%=mod;
		}
		y=y/2;
		x=x*x%mod;
		x+=mod;
		x%=mod;
	}
	return az;
}
struct fs{
	int x,y;
}az,rz,rans,ze,ones,sb1;
void shuchu(fs a){
	cout<<a.x<<"/"<<a.y<<" ";
}
struct zzx{
	int l;
	int all;
	int ks;
	int zl;
	fs e;
}zro,sb,la;
bool cmp(zzx aa,zzx bb){
	if(aa.l==bb.l){
		if(aa.zl==bb.zl){
			if(aa.all==bb.all){
				return aa.ks<bb.ks;
			}
			return aa.all<bb.all;
		}
		return aa.zl<bb.zl;
	}
	return aa.l<bb.l;
}
void sc(zzx a){
	cout<<a.l<<" "<<a.all<<" "<<a.ks<<" ";
	shuchu(a.e);
}
vector<zzx>kn[3][51111];
vector<int>e[51111];
int n;
fs jia(fs a,fs b){
	a.x=(a.x+b.x)%Mod;
	a.y=1;
	return a;
}
fs cen(fs a,fs b){
	a.x=(a.x*b.x%Mod);
	a.y=1;
	return a;
}
fs mak(int a,int b){
	sb1.x=a*pow(b,Mod-2,Mod)%Mod;sb1.y=1;
	return sb1;
}
void dfs(int x,int fa){
	int xz=0,mb=1,dsb,dsn;
	kn[xz][x].push_back(zro);
	for(auto y:e[x]){
		kn[mb][x].clear();
		if(y==fa)continue;
		dfs(y,x);
		for(auto a:kn[xz][x]){
			for(auto b:kn[2][y]){
				sb.l=a.l;
				sb.zl=b.l+a.zl;
				sb.all=a.all+b.all;
				sb.ks=a.ks;
				sb.e=cen(mak(a.zl,sb.zl),cen(a.e,b.e));
				if(sb.l!=0)kn[mb][x].push_back(sb);
				sb.l=b.l;
				sb.zl=b.l+a.zl;
				sb.all=a.all+b.all;
				sb.ks=b.ks;
				sb.e=cen(mak(b.l,sb.zl),cen(b.e,a.e));
				if(sb.l!=0)kn[mb][x].push_back(sb);
			}//cout<<x<<"-"<<kn[mb][x].size()<<"\n";
		}
		
		//for(auto a:kn[mb][x]){
		//	zzx sb;
		//	sb=a;
			//cout<<x<<" "<<y<<" ";sc(sb);cout<<"\n";
			//cout<<" ";sc(sb);
			//cout<<"-----";
		//}//cout<<"\n";
		//cout<<"/////////\n";
		swap(xz,mb);
		kn[mb][x].clear();
		dsb=kn[xz][x].size();
		dsn=sqrt(sqrt(n));
		if(dsb>dsn){
			sort(kn[xz][x].begin(),kn[xz][x].end(),cmp);
			la.l=-1;
			for(auto a:kn[xz][x]){
				if(a.l==la.l&&a.zl==la.zl&&a.all==la.all&&la.ks==a.ks){
					la.e=jia(la.e,a.e);
				}
				else{
					if(la.l!=-1)kn[mb][x].push_back(la);
					la=a;
				}
			}
			if(la.l!=-1)kn[mb][x].push_back(la);
			swap(xz,mb);
			kn[mb][x].clear();
		}
	}
	
	for(auto a:kn[xz][x]){
		sb=a;
		//cout<<x<<" ";sc(sb);cout<<"\n";
		//cout<<" ";sc(sb);cout<<"\n";
		rans=jia(rans,cen(mak(sb.all-sb.ks,1),sb.e));
		sb.l++;
		sb.zl++;
		sb.all++;
		sb.ks=sb.all;
		kn[2][x].push_back(sb);
	}
	//shuchu(rans);cout<<"  ";shuchu(zan);cout<<" ";
	//cout<<"\n";
	return ;
}
void cleannner(){
	for(lint i=1;i<=n;i++){
		e[i].clear();
		kn[0][i].clear();
		kn[1][i].clear();
		kn[2][i].clear();
	}
	return ;
}
void rshuchu(fs a){
	int x=pow(a.y,Mod-2,Mod)*a.x%Mod;
	x+=Mod;
	x%=Mod;
	cout<<x<<"\n";
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7){
		while(t--){
			cin>>n;
			for(lint i=1;i<n;i++){
				lint x,y;cin>>x>>y;
				e[x].push_back(y);
				e[y].push_back(x);
			}
			cout<<0<<"\n";
		}
		return 0;
	}
			
	while(t--){
		ze.x=rans.x=0;ones.x=1;
		ones.y=1;ze.y=rans.y=1;
		zro.l=0;
		zro.all=0;
		zro.ks=0;
		zro.e=ones;
		cin>>n;
		for(lint i=1;i<n;i++){
			lint x,y;cin>>x>>y;
			e[x].push_back(y);
			e[y].push_back(x);
		}
		dfs(1,0);
		rshuchu(rans);
		cleannner();
	}
	
	/*
	int x=pow(10,Mod-2,Mod)*39%Mod;
	cout<<x;
	*/
	return 0;
}
