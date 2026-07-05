#include "starmap.h" 
#include <bits/stdc++.h>
using namespace std;

int opt_c;

void init(int c,int t){
	opt_c=c;
	return ;
}

const int N=505;
int a[N][N];
int res[1000000];

//void report(int h){
//	printf("%d\n",h);
//}
//void invert(vector<int> fp){
//	for(int i:fp) printf("%d ",i);
//	printf("\n");
//}

vector<int> vp[300000];

void solve(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j){
    		a[i][j]=0;
		}
    	for(int i=0;i<m;++i) a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    	
    int ans=m;
    
    int point=0;
    
    for(int x=1;x<=n;++x){
    	for(int y=x+1;y<=n;++y){
    		for(int z=1;z<=n;++z) if(z!=x && z!=y && (a[x][y]+a[x][z]+a[y][z])<2 ){
    			ans+=3-2*(a[x][y]+a[x][z]+a[y][z]);
    			a[x][y]^=1; a[y][x]=a[x][y];
    			a[x][z]^=1; a[z][x]=a[x][z];
    			a[y][z]^=1; a[z][y]=a[y][z];
    			vp[++point]=vector<int>{x,y,z};
			}
		}
	}
	
	for(int x=1;x<=n;++x){
    	for(int y=x+1;y<=n;++y){
    		for(int z=1;z<=n;++z) if(z!=x && z!=y && (a[x][y]+a[x][z]+a[y][z])<2 ){
    			ans+=3-2*(a[x][y]+a[x][z]+a[y][z]);
    			a[x][y]^=1; a[y][x]=a[x][y];
    			a[x][z]^=1; a[z][x]=a[x][z];
    			a[y][z]^=1; a[z][y]=a[y][z];
    			vp[++point]=vector<int>{x,y,z};
			}
		}
	}
	
	for(int x=1;x<=n;++x){
    	for(int y=x+1;y<=n;++y){
    		for(int z=1;z<=n;++z) if(z!=x && z!=y && (a[x][y]+a[x][z]+a[y][z])<2 ){
    			ans+=3-2*(a[x][y]+a[x][z]+a[y][z]);
    			a[x][y]^=1; a[y][x]=a[x][y];
    			a[x][z]^=1; a[z][x]=a[x][z];
    			a[y][z]^=1; a[z][y]=a[y][z];
    			vp[++point]=vector<int>{x,y,z};
			}
		}
	}
	
	for(int x=1;x<=n;++x){
    	for(int y=x+1;y<=n;++y){
    		for(int z=1;z<=n;++z) if(z!=x && z!=y && (a[x][y]+a[x][z]+a[y][z])<2 ){
    			ans+=3-2*(a[x][y]+a[x][z]+a[y][z]);
    			a[x][y]^=1; a[y][x]=a[x][y];
    			a[x][z]^=1; a[z][x]=a[x][z];
    			a[y][z]^=1; a[z][y]=a[y][z];
    			vp[++point]=vector<int>{x,y,z};
			}
		}
	}
	
	for(int x=1;x<=n;++x){
    	for(int y=x+1;y<=n;++y){
    		for(int z=1;z<=n;++z) if(z!=x && z!=y && (a[x][y]+a[x][z]+a[y][z])<2 ){
    			ans+=3-2*(a[x][y]+a[x][z]+a[y][z]);
    			a[x][y]^=1; a[y][x]=a[x][y];
    			a[x][z]^=1; a[z][x]=a[x][z];
    			a[y][z]^=1; a[z][y]=a[y][z];
    			vp[++point]=vector<int>{x,y,z};
			}
		}
	}
	
	report(ans);
		
	if(point<=p){
		for(int i=1;i<=point;++i) invert(vp[i]);
	}
} 

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v){
    	if(5<=opt_c && opt_c<=7){
    		solve(n,m,k,p,u,v);
    		return ;
		}
    	
    	int cnt=0;
    	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j){
    		a[i][j]=0;
		}
    	for(int i=0;i<m;++i) a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    	for(int S=1;S<(1<<n);++S){
    		int tmp=0;
    		vector<int> vec;
    		for(int i=1;i<=n;++i) if((S>>(i-1))&1){
    			vec.push_back(i);
    			++tmp;
			}
			if(tmp==k) vp[++cnt]=vec;
		}
		
		int ans=m;
		int point=0;
		while(1){
			int opt=1;
			for(int i=1;i<=cnt;++i){
				int deta=0;
				for(int j=0;j<k;++j){
					for(int t=j+1;t<k;++t){
						deta+=(a[vp[i][j]][vp[i][t]]?-1:1);
					}
				}
				if(deta>0){
					ans+=deta;
					for(int j=0;j<k;++j){
					for(int t=j+1;t<k;++t){
						int now=a[vp[i][j]][vp[i][t]]^1;
						a[vp[i][j]][vp[i][t]] = a[vp[i][t]][vp[i][j]] =now;
					}
					}
					res[++point]=i;
					opt=0; break;
				}
			}
			if(opt) break;
		}
		
		report(ans);
		
		if(point<=p){
			for(int i=1;i<=point;++i) invert(vp[res[i]]);
		}
	}
	
	
//int main(){
//	freopen("starmap4.in","r",stdin);
//	int c,T; scanf("%d%d",&c,&T);
//	opt_c=5;
//	while(T--){
//		int n,m,k,p;
//	scanf("%d%d%d%d",&n,&m,&k,&p);
//	vector<int> u,v;
//	u.resize(m); v.resize(m);
//	for(int i=0;i<m;++i) scanf("%d%d",&u[i],&v[i]);
//	starmap(n,m,k,p,u,v);
//	}
//	
//}
