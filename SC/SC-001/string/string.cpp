#include <cstdio>
#include <queue>
using namespace std;
const int N=201,M=3001,P=80,PIN=1061109567;
struct State{
	int u,v,w; bool x;
};
struct Arrow{
	int w; bool x; Arrow *p;
}f[M][N][P][2];
int n,m,p,ne[N],to[N][2],dep[N];
queue<State> dl; char a[N],res[M*N];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int i,j,k,t,su,sv,sw,tu,tv,tw,pu,pv,pw,ans;
	bool sx,tx,px; Arrow *s1;
	for(scanf("%*d%d",&t);t>0;t--){
		scanf("%d%d%s",&n,&m,&a[1]);
		for(p=0;p<=m;p++) if(p*(p-1)/2>m) break;
		to[0][a[1]-'0']=1,to[0]['1'-a[1]]=0,ne[1]=0,dep[0]=1;
		if(n==1) to[1][0]=to[0][0],to[1][1]=to[0][1];
		else to[1][a[2]-'0']=2,to[1]['1'-a[2]]=to[0]['1'-a[2]];
		for(i=2;i<=n;i++){
			ne[i]=to[ne[i-1]][a[i]-'0'];
			if(i==n) to[i][0]=to[ne[i]][0],to[i][1]=to[ne[i]][1];
			else to[i][a[i+1]-'0']=i+1,to[i]['1'-a[i+1]]=to[ne[i]]['1'-a[i+1]];
		}
		for(i=1;i<=n;i++) dep[i]=dep[ne[i]]+1;
		for(i=0;i<=m;i++)
			for(j=0;j<=n;j++)
				for(k=0;k<=p;k++) f[i][j][k][0].w=f[i][j][k][1].w=-1;
		while(!dl.empty()) dl.pop();
		f[0][0][0][0].w=0,dl.push({0,0,0,0}),ans=-1;
		while(!dl.empty()){
			su=dl.front().u,sv=dl.front().v,sw=dl.front().w,sx=dl.front().x,dl.pop();
			if(su==m&&sx){ ans=f[su][sv][sw][sx].w; break; }
			for(i=0;i<2;i++){
				tv=to[sv][i],tw=sw+(!i?(dep[sv]-dep[tv]+1-(sv==n)):0);
				tu=su+tw+dep[tv]-1-(tv==n),tx=(sx||tv==n);
				if(tu>m||f[tu][tv][tw][tx].w>=0) continue;
				f[tu][tv][tw][tx].w=f[su][sv][sw][sx].w+1;
				f[tu][tv][tw][tx].p=&f[su][sv][sw][sx];
				f[tu][tv][tw][tx].x=i,dl.push({tu,tv,tw,tx});
			}
		}
		if(ans<0){ puts("Impossible"); continue; }
		for(s1=&f[su][sv][sw][sx],i=ans;i>0;i--)
			res[i]=s1->x+'0',s1=s1->p;
		for(i=1;i<=ans;i++) putchar(res[i]);
		putchar('\n');
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}