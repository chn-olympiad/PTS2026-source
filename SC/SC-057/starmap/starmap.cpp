#include "starmap.h"
#include <map>
#include <algorithm>
//using namespace std;
//void report(int c) {
////    grader::report(c);
//}
//void invert(std::vector<int> s) {
////    grader::invert(s);
//}

namespace MyCodeWorkUsedWhenkIsthere{
	#define pii std::pair<int,int>
	#define mk std::make_pair
	#define pb emplace_back
	#define se second
	#define fi first
	const int Max=5e2+10; 
	std::map<pii,int>vis;int d[Max];
	int N;
	int GetAns(int x){
		int ans=0,res=0;
		for(int i=1;i<=N;++i){
			if(i==x)continue;
			int flag=vis.find(mk(i,x))!=vis.end();
			int num=d[i]-flag;
			num&=1;flag^=num;
			ans+=!flag;
			res+=flag; 
		}
		return ans/2+res;;
	} 
	
	void work(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
		N=n;vis.clear();for(int i=1;i<=n;++i)d[i]=0;
		for(int i=0;i<m;++i)vis[mk(u[i],v[i])]=vis[mk(v[i],u[i])]=1,d[u[i]]++,d[v[i]]++;
		int now=1,ans=-1;
		for(int i=1;i<=n;++i){
			int val=GetAns(i);
			if(val>ans){ans=val,now=i;}
		}
		ans=ans+(n-1)*(n-2)/2;
		report(ans);
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				if(i==now||j==now)continue;
				if(vis.find(mk(i,j))==vis.end()){
					std::vector<int>res;res.clear(); 
					res.pb(i);res.pb(j);res.pb(now);
					if(!p)return;--p;
					invert(res);
				}
			}
		}
		std::vector<int>Res;int x=0;Res.clear();
		for(int i=1;i<=n;++i){
			if(i==now)continue;
			int flag=vis.find(mk(i,now))!=vis.end();
			int num=d[i]-flag;
			num&=1;flag^=num;
			if(!flag){Res.pb(i);++x;}
		}
//		return;
		for(int i=0;i+1<x;i+=2){
			std::vector<int>res;res.clear();
			res.pb(now);res.pb(Res[i+1]);res.pb(Res[i]);
			if(!p)return;--p;
			invert(res);
		}
		
	}
	
	#undef pb
	#undef pii
	#undef mk
	#undef se
	#undef fi
}

namespace MyCodeWorkUsedWhenkIstwo{
	#define pii std::pair<int,int>
	#define mk std::make_pair
	#define pb emplace_back
	#define se second
	#define fi first
	const int Max=5e2+10; 
	std::map<pii,int>vis;int d[Max];
	int N;
	void work(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
		report(n*(n-1)/2);vis.clear();
		for(int i=0;i<m;++i){vis[mk(u[i],v[i])]=1;}		
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				if(vis.find(mk(i,j))==vis.end()){
					std::vector<int>res;res.clear();
					res.pb(i);res.pb(j);invert(res);
				}
			}
		}
	}
	
	#undef pb
	#undef pii
	#undef mk
	#undef se
	#undef fi
}


namespace MyCodeWorkUsedBaoli{
	#define pii std::pair<int,int>
	#define mk std::make_pair
	#define pb emplace_back
	#define se second
	#define fi first
	const int Max=5e2+10;
	std::map<pii,int>vis;
	int Vis[Max],N,K,P,lim[Max],a[Max];
	
	void Invert(std::vector<int>x){
		if(P){--P;invert(x);}
	}
	bool cmp(pii a,pii b){return a>b;}
	int GetAns(std::vector<int>a,int opt=0){
		std::vector<pii>val;int Num=0,ans=0,SIZ=0;
		for(int i=1;i<=N;++i)Vis[i]=0;
		for(auto x:a)Vis[x]=1;
		for(int i=1;i<=N;++i){
			if(Vis[i])continue;
			int x=0,y=0;++Num;
			for(auto z:a){
				if(vis.find(mk(i,z))==vis.end()){
					++y;
				}else ++x;
			}
			int num=0; 
			for(int j=1;j<=N;++j){
				if(Vis[j]||i==j)continue;
				if(vis.find(mk(i,j))==vis.end()){
					++num;
					if(i<j)++SIZ; 
					if(opt){
						if(i<j)continue;
						std::vector<int>b=a;
						b.pb(i);b.pb(j);
						Invert(b);
					}
				}
			}
			if(num&1)std::swap(x,y);
			ans+=x;val.pb(mk(y-x,i));
		}
		int NumHave=0,NumNo=0;
		int siz=a.size();
		for(int i=0;i<siz;++i){
			for(int j=0;j<i;++j){
				int x=a[i],y=a[j];
				if(vis.find(mk(x,y))!=vis.end())++NumHave;
				else ++NumNo;
			}
		}
		if(SIZ&1)std::swap(NumNo,NumHave);
		sort(val.begin(),val.end(),cmp);
		int z=val.size();
		ans+=(Num-1)*(Num)/2;int res=NumHave;
		
		int lim=z/2;int Pos=0;
		int BeG=0;
		for(int i=1;i<=lim;++i){
			std::swap(NumHave,NumNo);
			int Val=0;Val=NumHave;
			int x=2*i-1,y=2*i;
			--x;--y;int vx=val[x].fi,vy=val[y].fi;
			BeG+=vx+vy-1;
			if(BeG+Val>res){res=BeG+Val;Pos=i;}
		}
		ans+=res;
		if(opt){
			for(int i=1;i<=Pos;++i){
				int x=2*i-1,y=2*i;
				--x;--y;
				int vx=val[x].se,vy=val[y].se;
				std::vector<int>b=a;
				b.pb(vx);b.pb(vy);
				Invert(b);
			}
		}
		
//		for(int i=1;i<=p;++i){
//			int x=2*i-1,y=2*i;
//			--x;--y;int vx=val[x].se,vy=val[y].se;
//			if(opt){
//				std::vector<int>b=a;
//				b.pb(vx);b.pb(vy);
//				Invert(b);
//			}else{
//				res+=val[x].fi+val[y].fi;
//			}
//		}
//		int I=p+1;
//		int X=2*I-1,Y=2*I;
//		--X,--Y;int TheLastPair=val[X].fi+val[Y].fi;
//		int VX=val[X].se,VY=val[Y].se;ans+=res;
//		if(p&1){
//			if(NumNo<TheLastPair+NumHave){
//				ans+=TheLastPair+NumHave;
//				if(opt){
//					std::vector<int>b=a;
//					b.pb(VX);b.pb(VY);
//					Invert(b);
//				}
//			}else{
//				ans+=NumNo;
//			}
//		}else {
//			if(NumHave<TheLastPair+NumNo){
//				ans+=TheLastPair+NumNo;
//				if(opt){
//					std::vector<int>b=a;
//					b.pb(VX);b.pb(VY);
//					Invert(b);
//				}
//			}else ans+=NumHave;
//		}
		return ans;
	}
	int ans=0,pos=0;
	void chk(int val){
		std::vector<int>b;
		for(int i=1;i<=K;++i)b.pb(a[i]);
		int res=GetAns(b);
		if(res>ans){ans=res;pos=val;}
	}
	
	void dfs(int dep,int las,int val){
		if(dep==K+1){chk(val);return;}
		for(int i=las+1;i<=N;++i){
			a[dep]=i;dfs(dep+1,i,val|(1<<(i-1)));
		}
	}
	
	
	void work(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){//处理边的时候 map 要加双向边 
		vis.clear();for(int i=0;i<m;++i)vis[mk(u[i],v[i])]=vis[mk(v[i],u[i])]=1;
		K=k-2,N=n,P=p;ans=0,pos=0;
//		for(int i=n,z=k-2;i>=1&&z>=1;--i,--z)lim[z]=i;
		dfs(1,0,0);
		std::vector<int>b;
		for(int i=1;i<=n;++i){
			if((pos>>(i-1))&1)b.pb(i);
		}
		report(ans);
		GetAns(b,1);
	} 
	
	
	#undef pb
	#undef pii
	#undef mk
	#undef se
	#undef fi
}

int TheFlagofTheCase; 

void init(int c, int t) {
    return;
}


void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	if(k==2)MyCodeWorkUsedWhenkIstwo::work(n,m,k,p,u,v);
	else if(k==3)MyCodeWorkUsedWhenkIsthere::work(n,m,k,p,u,v);
    else if(n<=18)MyCodeWorkUsedBaoli::work(n,m,k,p,u,v);
}

//int main(){}

/*
嘻嘻嘻，两道函数式交互/ll
注意，这道题的 checker 只用来检测构造是否合法，
本身不会检测最大值是否正确，同时需要注意，我们只有 1.5s 的时间。
目前的 k=3 的做法可以过样例，但是不能证明其正确性。
尝试对其进行推广。
简单来说如果要选择 k 个数，那么我们钦定其中 k-2 个数不变，
用另外两个数将剩下的 (n-k+2) 个点变成完全图。在通过若干此操作调整
这 k-2 与其余点之间的边。 


*/