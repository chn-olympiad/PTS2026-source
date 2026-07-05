//蔡青辰 SN-0063 西安高新区第三初级中学 
//猜想正解：转化成一个值描述集合大小关系。
//即F(i)=Sigma(j\in I)F(j)X^rank(j)。
//X是充分大的数。
//我是不是脑子有病？ 
//打一个性质A，4分。 
//话说CCF能否回头是岸？怀念省选还有蓝题的时候。
//未来的CSP-J会有四道黑题吗？ 
//FFT不高兴。 
//初二退役，有点儿早了吧？ 
#include<iostream>
#include<cstdlib>
#include<time.h>
#include<vector>
using namespace std;
int c,n,u,v,d[100000],cen,s,t,ox,oy,r,cx[3],cy[3],sx,sy,ans,m;
int fa[100000],dep[100000],sn[100000],sz[100000],tp[100000];
vector<int> tr[100000];
int rnk(int x,int y){
	if(x==cen){
		if(y==cen)return 1;
		else return 2;
	}else{
		if(y==cen)return 2;
		else{
			if(x==y)return 1;
			else return 3;
		}
	}return -1;
}void dfs1(int x){
	sz[x]=1,sn[x]=-1;
	for(auto i:tr[x]){
		if(i!=fa[x]){
			fa[i]=x,dep[i]=dep[x]+1,dfs1(i),sz[x]+=sz[i];
			if(sn[x]==-1||sz[sn[x]]<sz[i])sn[x]=i;
		}
	}return;
}void dfs2(int x,int t){
	tp[x]=t;
	if(sn[x]!=-1)dfs2(sn[x],t);
	for(auto i:tr[x]){
		if(i!=fa[x]&&i!=sn[x])dfs2(i,i);
	}return;
}int lca(int x,int y){
	while(tp[x]!=tp[y]){
		if(dep[tp[x]]<dep[tp[y]])x^=y,y^=x,x^=y;
		x=fa[tp[x]];
	}if(dep[x]<dep[y])return x;
	return y;
}int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=0;i<n-1;i++){
		scanf("%d%d",&u,&v),u--,v--,d[u]++,d[v]++;
		tr[u].push_back(v),tr[v].push_back(u);
	}scanf("%d",&m);
	if(c<=2){
		if(c==2||c==0)dfs1(0),dfs2(0,0);
		if(c==1)for(int i=0;i<n;i++)if(d[i]==n-1)cen=i;
		for(int i=0;i<m;i++){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r),s--,t--,ans=0;
			if(c==1){
				if(ox){
				    if(s==cen){
					    if(t==cen)cx[0]=s,sx=1;
					    else cx[0]=s,cx[1]=t,sx=2;
				    }else{
					    if(t==cen)cx[0]=s,cx[1]=t,sx=2;
					    else cx[0]=s,cx[1]=t,cx[2]=cen,sx=3;
				    }
			    }else cx[0]=s,sx=1;
			    if(oy){
				    if(s==cen){
					    if(t==cen)cy[0]=s,sy=1;
					    else cy[0]=s,cy[1]=t,sy=2;
				    }else{
					    if(t==cen)cy[0]=s,cy[1]=t,sy=2;
					    else cy[0]=s,cy[1]=t,cy[2]=cen,sy=3;
				    }
			    }else cy[0]=t,sy=1;
			    for(int j=0;j<sx;j++){
				    for(int k=0;k<sy;k++){
					    ans+=(rnk(cx[j],cy[k])<=r);
				    }
			    }printf("%d\n",ans);
			}else{
				if(ox&&oy)printf("%d\n",dep[s]+dep[t]-dep[lca(s,t)]-dep[lca(s,t)]+1);
				else if(ox||oy)putchar('1'),putchar('\n');
				else putchar('0'),putchar('\n');
			}
		}
	}else{
		srand(time(0));
		for(int j=0;j<m;j++)printf("%d\n",rand());
	}return 0;
}//FFT_NTT_Cthtolly_ODT_CSP_J_S_NOIP_SNOI_++RP 
